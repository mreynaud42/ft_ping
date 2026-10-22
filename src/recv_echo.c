#include "ft_ping.h"
#include <time.h>

extern int volatile stop;

/*
** brief: Set a receive timeout on fd via SO_RCVTIMEO.
**
** @param fd  Socket to configure.
** @param sec     Timeout in seconds.
**
** @return 0 on success, -1 on failure.
*/
static int	set_recv_timeout(int fd, time_t sec)
{
	struct timeval	timeout;

	timeout.tv_sec = sec;
	timeout.tv_usec = 0;
	return (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout,
			sizeof(timeout)));
}

/*
** brief: Compute RTT in ms from an Echo Reply payload holding a timeval.
**
** @param payload      Bytes after the ICMP header.
** @param payload_len  Length of the payload in bytes.
**
** @return RTT in milliseconds, or 0.0 if the payload is too short.
*/
static double	calc_rtt_ms(const unsigned char *payload, size_t payload_len)
{
	struct timeval	now;
	struct timeval	*sent;

	if (payload_len < sizeof(struct timeval))
		return (0.0);
	sent = (struct timeval *)payload;
	gettimeofday(&now, NULL);
	return ((double)(now.tv_sec - sent->tv_sec) * 1000.0
		+ (double)(now.tv_usec - sent->tv_usec) / 1000.0);
}

/*
** brief: Parse a received IP datagram and process its ICMP message.
**
** Validates the IP and ICMP headers. For a matching Echo Reply,
** updates the packet size, TTL and RTT, prints the reply unless quiet
** mode is enabled, and updates the ping statistics. Other ICMP
** messages are passed to print_icmp(), except ICMP_ECHO messages.
**
** @param buf   Raw received buffer.
** @param n     Number of bytes received.
** @param ping  Ping session containing packet, options, host and stats.
** @param seq   Expected ICMP sequence number.
**
** @return 0 if a matching Echo Reply is processed, otherwise the
**         return value from print_icmp() for other ICMP messages,
**         or -1 if the packet is ignored.ply, -1 to ignore it.
*/
static int	parse_echo_reply(const unsigned char *buf, ssize_t n, t_ping *ping, uint16_t seq)
{
	const struct iphdr		*ip;
	const struct icmphdr	*icmp;
	size_t					ip_hlen;
	size_t					icmp_off;

	if ((size_t)n < sizeof(struct iphdr))
		return -1;
	ip = (const struct iphdr *)buf;
	ip_hlen = (size_t)ip->ihl * 4;
	if (ip_hlen < sizeof(struct iphdr) || \
			(size_t)n < ip_hlen + sizeof(struct icmphdr))
		return -1;
	icmp = (const struct icmphdr *)(buf + ip_hlen);
	if (icmp->type != ICMP_ECHOREPLY)
	{
		if (icmp->type != ICMP_ECHO)
			return print_icmp(buf, n, ping);
		return -1;
	}
	if (icmp->un.echo.id != ping->packet.id)
		return -1;
	ping->packet.size = n - ip_hlen;
	ping->packet.ttl = ip->ttl;
	icmp_off = ip_hlen + sizeof(struct icmphdr);
	ping->packet.rtt = calc_rtt_ms(buf + icmp_off, (size_t)n - icmp_off);
	if (!(ping->opts.flags & FLAG_QUIET))
		print_request(&ping->packet, seq, ping->host.ip_str);
	calc_stats(&ping->stats, ping->packet.rtt);
	ping->stats.nb_packet_recv++;
	return 0;
}

/*
** brief: Receive an ICMP Echo Reply or other ICMP message.
**
** Waits for a reply until the timeout expires, or until the expected
** number of packets have been received. If an Echo Reply is received,
** the packet size, TTL and RTT are updated, the reply is printed
** unless quiet mode is enabled, and the ping statistics are updated.
** Other ICMP messages are passed to print_icmp(), except ICMP_ECHO
** messages. If the timeout expires, -2 is returned. If the socket
** is closed or an error occurs, -1 is returned.
**
** @param ping  Ping session containing packet, options, host and stats.
** @param seq   Expected ICMP sequence number.
**
** @return 0 if a matching Echo Reply is processed, -2 if the timeout
**         expires, or -1 if the socket is closed or an error occurs.
*/
int	recv_echo_reply(t_ping *ping, uint16_t seq)
{
	unsigned char	buf[IP_MAXPACKET];
	ssize_t			n;
	double			timeout;
	struct timespec	start;
	struct timespec	now;

	if (!ping || ping->packet.fd < 0)
		return -1;
	clock_gettime(CLOCK_MONOTONIC, &start);
	while (!stop)
	{
		if (ping->stats.nb_packet_recv + ping->stats.nb_packet_icmp == ping->stats.nb_packet)
			break;
		clock_gettime(CLOCK_MONOTONIC, &now);
		timeout = ping->opts.interval - (now.tv_sec - start.tv_sec);
		if (timeout <= 0)
			return -2;
		if (set_recv_timeout(ping->packet.fd, timeout) < 0)
			return -1;
		n = recvfrom(ping->packet.fd, buf, sizeof(buf), 0, NULL, NULL);
		if (n < 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				return -2;
			return -1;
		}
		if (parse_echo_reply(buf, n, ping, seq) == 0)
			return 0;
	}
	if (stop)
		return -1;
	return -2;
}
