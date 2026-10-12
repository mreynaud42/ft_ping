
#ifndef FT_PING_H
# define FT_PING_H

#include "struct_ping.h"
#include "print_ping.h"

#include <signal.h>
#include <errno.h>

#define E_MISS_HOST		"missing host operand"
#define E_INVALID_OPT	"invalid option -- '%s'"
#define E_UNKNOWN_OPT	"unrecognized option '%s'"
#define E_UNKNOWN_HOST	"unknown host"

#define FLAG_HELP		1 << 0
#define FLAG_USAGE		1 << 1
#define FLAG_VERBOSE	1 << 2

#define ERR_INVALID_OPT	1
#define ERR_UNKNOWN_OPT	2

#define ICMP_PAYLOAD_SIZE	56
#define ICMP_PACKET_SIZE	(sizeof(struct icmphdr) + ICMP_PAYLOAD_SIZE)

int		parsing_ping(const int argc, const char *argv[], t_opts *opts);
void	findopt(const int argc, const char *argv[], t_opts *opts);
int		host_to_ipv4(const char *host, t_host *dst);
int		send_echo_request(const t_packet *ping_packet, const t_host *host, const uint16_t seq);
int		recv_echo_reply(t_packet *packet, const uint16_t seq, int flags);
void	calc_stats(t_stats *stats, double rtt);
void	init_signal();

const char	*icmp_get_message(uint8_t type, uint8_t code);

#endif
