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
** brief: Parse one received datagram; accept only a matching Echo Reply.
**
** On match, fills packet->size, packet->ttl and packet->rtt. Other ICMP
** types are ignored; with FLAG_VERBOSE they are dumped via print_icmp
** (except ICMP_ECHO).
**
** @param buf     Raw buffer (IP header + ICMP).
** @param n       Number of bytes received.
** @param packet  Session packet (id in, size/ttl/rtt out).
** @param seq     Expected ICMP sequence number.
** @param flags   Option flags (FLAG_VERBOSE).
**
** @return 0 if this packet is our Echo Reply, -1 to ignore it.
*/
static int	parse_echo_reply(const unsigned char *buf, ssize_t n, t_packet *packet, uint16_t seq, int flags)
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
		if (flags & FLAG_VERBOSE && icmp->type != ICMP_ECHO)
			print_icmp(buf, n);
		return (-1);
	}
	if (icmp->un.echo.id != packet->id || icmp->un.echo.sequence != seq)
		return -1;
	packet->size = n - ip_hlen;
	packet->ttl = ip->ttl;
	icmp_off = ip_hlen + sizeof(struct icmphdr);
	packet->rtt = calc_rtt_ms(buf + icmp_off, (size_t)n - icmp_off);
	return 0;
}

/*
** brief: Wait for a matching ICMP Echo Reply on packet->fd.
**
** Sets SO_RCVTIMEO to opts->interval seconds, then loops recvfrom until a
** reply with packet->id and seq is found, the timeout fires, or stop is set.
** On success fills packet->size, packet->ttl and packet->rtt.
**
** @param packet  Session packet (fd/id in, size/ttl/rtt out).
** @param seq     Expected ICMP sequence number.
** @param opts    Options (interval timeout, verbose flags).
**
** @return 0 on match, -2 on timeout, -1 on error or stop.
*/
int	recv_echo_reply(t_packet *packet, uint16_t seq, t_opts *opts)
{
	unsigned char	buf[IP_MAXPACKET];
	ssize_t			n;
	double			timeout;
	struct timespec	start;
	struct timespec	now;

	if (!packet || packet->fd < 0)
		return (-1);
	clock_gettime(CLOCK_MONOTONIC, &start);
	while (!stop)
	{
		clock_gettime(CLOCK_MONOTONIC, &now);
		timeout = opts->interval - (now.tv_sec - start.tv_sec);
		if (timeout <= 0)
			return -2;
		if (set_recv_timeout(packet->fd, timeout) < 0)
			return -1;
		n = recvfrom(packet->fd, buf, sizeof(buf), 0, NULL, NULL);
		if (n < 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				return -2;
			return -1;
		}
		if (parse_echo_reply(buf, n, packet, seq, opts->flags) == 0)
			return 0;
	}
	return -1;
}
