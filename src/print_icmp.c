#include "ft_ping.h"

/*
** brief: Print the outer ICMP error line (bytes from src and message).
**
** @param ip    Outer IP header of the received datagram.
** @param icmp  Outer ICMP header (type/code for the message).
**
** @return void
*/
static void	print_icmp_reply(const struct iphdr *ip, const struct icmphdr *icmp)
{
	char	src[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &ip->saddr, src, sizeof(src));

	printf("%d bytes from %s", ntohs(ip->tot_len) - (ip->ihl * 4), src);
	printf(": %s\n", icmp_get_message(icmp->type, icmp->code));
}

/*
** brief: Dump the inner IP header in hex and labeled fields.
**
** @param ip  Inner IP header copied from the ICMP error payload.
**
** @return void
*/
static void	print_iphdr(const struct iphdr *ip)
{
	char	src[INET_ADDRSTRLEN];
	char	dst[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &ip->saddr, src, sizeof(src));
	inet_ntop(AF_INET, &ip->daddr, dst, sizeof(dst));

	printf("IP Hdr Dump:\n ");
	for (size_t i = 0; i < ip->ihl * 2; ++i)
		printf("%04x ", ntohs(*((uint16_t *)ip + i)));
	printf("\n");

	printf("Vr HL TOS  Len   ID Flg  off TTL Pro  cks      Src	Dst	Data\n");
	printf(" %1x", ip->version);							// Vr
	printf("  %1x", ip->ihl);								// HL
	printf("  %02x", ip->tos);								// TOS
	printf(" %04x", ntohs(ip->tot_len));					// Len
	printf(" %04x", ntohs(ip->id));							// ID
	printf("   %1x", (ntohs(ip->frag_off) & 0xe000) >> 13); // Flg
	printf(" %04x", ntohs(ip->frag_off) & 0x1fff);			// off
	printf("  %02x", ip->ttl);								// TTL
	printf("  %02x", ip->protocol);							// Pro
	printf(" %04x", ntohs(ip->check));						// cks
	printf(" %s", src);										// Src
	printf(" %s ", dst);									// Dst

	for (size_t i = sizeof(struct iphdr); i < ip->ihl * 2; ++i)
		printf("%04x ", ntohs(*((uint16_t *)ip + i)));		// Data
	printf("\n");
}

/*
** brief: Print the inner ICMP header (type, code, size, id, seq).
**
** @param icmp  Inner ICMP header of the original echo request.
**
** @return void
*/
static void	print_icmphdr(const struct icmphdr *icmp)
{
	printf("ICMP:");
	printf(" type %d", icmp->type);
	printf(", code %d", icmp->code);
	printf(", size %ld", sizeof(icmp) * 8);
	printf(", id 0x%04x", icmp->un.echo.id);
	printf(", seq 0x%04x\n", icmp->un.echo.sequence);
}

/*
** brief: Print a verbose dump of an ICMP error datagram.
**
** Parses the outer IP/ICMP headers and the encapsulated original
** IP/ICMP, then prints reply, IP dump, and ICMP fields. Silent if
** the buffer is too short.
**
** @param buf  Raw received buffer (outer IP + ICMP + inner IP/ICMP).
** @param n    Number of bytes in buf.
**
** @return void
*/
int	print_icmp(const unsigned char *buf, ssize_t n, t_ping *ping)
{
	const struct iphdr		*outer_ip;
	const struct icmphdr	*outer_icmp;
	size_t					outer_hlen;
	const struct iphdr		*inner_ip;
	const struct icmphdr	*inner_icmp;
	size_t					inner_hlen;
	const unsigned char		*inner_buf;

	if (n < (ssize_t)sizeof(struct iphdr))
		return -1;

	outer_ip = (const struct iphdr *)buf;
	outer_hlen = (size_t)outer_ip->ihl * 4;

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr)))
		return -1;

	outer_icmp = (const struct icmphdr *)(buf + outer_hlen);

	inner_buf = buf + outer_hlen + sizeof(struct icmphdr);

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr)
		+ sizeof(struct iphdr)))
		return -1;

	inner_ip = (const struct iphdr *)inner_buf;
	inner_hlen = (size_t)inner_ip->ihl * 4;

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr)
		+ inner_hlen + sizeof(struct icmphdr)))
		return -1;

	inner_icmp = (const struct icmphdr *)(inner_buf + inner_hlen);
	if (inner_icmp->un.echo.id != ping->packet.id)
		return -1;
	ping->stats.nb_packet_icmp++;
	print_icmp_reply(outer_ip, outer_icmp);
	if (ping->opts.flags & FLAG_VERBOSE)
	{
		print_iphdr(inner_ip);
		print_icmphdr(inner_icmp);
	}
	if (outer_icmp->type == ICMP_DEST_UNREACH)
		return -1;
	return 0;
}
