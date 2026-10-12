
#include "ft_ping.h"

static void	print_icmp_reply(const struct iphdr *ip, const struct icmphdr *icmp)
{
	char src[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &ip->saddr, src, sizeof(src));

	printf("%d bytes from %s", ntohs(ip->tot_len) - (ip->ihl * 4), src);
	printf(": %s\n", icmp_get_message(icmp->type, icmp->code));
}

static void	print_iphdr(const struct iphdr *ip)
{
	char src[INET_ADDRSTRLEN];
	char dst[INET_ADDRSTRLEN];

	inet_ntop(AF_INET, &ip->saddr, src, sizeof(src));
	inet_ntop(AF_INET, &ip->daddr, dst, sizeof(dst));

	printf("IP Hdr Dump:\n ");
	for (size_t i = 0; i < ip->ihl*2; ++i)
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

	for (size_t i = sizeof(struct iphdr); i < ip->ihl*2; ++i)
		printf("%04x ", ntohs(*((uint16_t *)ip + i)));		// Data
	printf("\n");
}

static void	print_icmphdr(const struct icmphdr *icmp)
{
	printf("ICMP:");
	printf(" type %d", icmp->type);
	printf(", code %d", icmp->code);
	printf(", size %ld", sizeof(icmp));
	printf(", id 0x%04x", icmp->un.echo.id);
	printf(", seq 0x%04x\n", icmp->un.echo.sequence);
}

void	print_icmp(const unsigned char *buf, ssize_t n)
{
	const struct iphdr		*outer_ip;
	const struct icmphdr	*outer_icmp;
	size_t					outer_hlen;
	const struct iphdr		*inner_ip;
	const struct icmphdr	*inner_icmp;
	size_t					inner_hlen;
	const unsigned char		*inner_buf;

	if (n < (ssize_t)sizeof(struct iphdr))
		return ;

	outer_ip = (const struct iphdr *)buf;
	outer_hlen = (size_t)outer_ip->ihl * 4;

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr)))
		return ;

	outer_icmp = (const struct icmphdr *)(buf + outer_hlen);

	inner_buf = buf + outer_hlen + sizeof(struct icmphdr);

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr) + sizeof(struct iphdr)))
		return ;

	inner_ip = (const struct iphdr *)inner_buf;
	inner_hlen = (size_t)inner_ip->ihl * 4;

	if (n < (ssize_t)(outer_hlen + sizeof(struct icmphdr) + inner_hlen + sizeof(struct icmphdr)))
		return ;

	inner_icmp = (const struct icmphdr *)(inner_buf + inner_hlen);
	
	print_icmp_reply(outer_ip, outer_icmp);
	print_iphdr(inner_ip);
	print_icmphdr(inner_icmp);
}