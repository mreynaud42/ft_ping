#include "ft_ping.h"

#include <netinet/ip_icmp.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <stdint.h>
#include <unistd.h>

#define ICMP_PAYLOAD_SIZE	56
#define ICMP_PACKET_SIZE	(sizeof(struct icmphdr) + ICMP_PAYLOAD_SIZE)

/*
** brief: Compute the Internet checksum (one's complement) over a buffer.
**
** @param data  Buffer to checksum (typically an ICMP message).
** @param len   Length of the buffer in bytes.
**
** @return 16-bit checksum in network byte order field form.
*/
static uint16_t	icmp_checksum(const void *data, size_t len)
{
	const uint16_t	*words;
	uint32_t		sum;
	size_t			nleft;

	words = (const uint16_t *)data;
	sum = 0;
	nleft = len;
	while (nleft > 1)
	{
		sum += *words++;
		nleft -= 2;
	}
	if (nleft == 1)
		sum += *(const uint8_t *)words;
	sum = (sum >> 16) + (sum & 0xffff);
	sum += (sum >> 16);
	return ((uint16_t)~sum);
}

/*
** brief: Build and send one ICMP Echo Request to host->addr.
**
** @param sockfd  Raw ICMP socket from open_icmp_socket.
** @param host    Resolved host (uses host->addr for sendto).
** @param id      ICMP identifier (typically getpid() & 0xFFFF).
** @param seq     ICMP sequence number.
**
** @return 0 on success, -1 on send failure.
*/
int	send_echo_request(int sockfd, const t_host *host, uint16_t id, uint16_t seq)
{
	unsigned char		packet[ICMP_PACKET_SIZE];
	struct icmphdr		*icmp;
	struct timeval		tv;
	ssize_t				sent;

	if (!host || sockfd < 0)
		return (-1);
	memset(packet, 0, sizeof(packet));
	icmp = (struct icmphdr *)packet;
	icmp->type = ICMP_ECHO;
	icmp->code = 0;
	icmp->un.echo.id = id;
	icmp->un.echo.sequence = seq;
	gettimeofday(&tv, NULL);
	memcpy(packet + sizeof(struct icmphdr), &tv, sizeof(tv));
	icmp->checksum = 0;
	icmp->checksum = icmp_checksum(packet, sizeof(packet));
	sent = sendto(sockfd, packet, sizeof(packet), 0, 
		(struct sockaddr *)&host->addr, sizeof(host->addr));
	if (sent < 0 || (size_t)sent != sizeof(packet))
		return (-1);
	return (0);
}
