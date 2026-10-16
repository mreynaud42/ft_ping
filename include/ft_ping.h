#ifndef FT_PING_H
# define FT_PING_H

#include "struct_ping.h"
#include "print_ping.h"

#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>

#define E_MISS_HOST		"missing host operand"
#define E_INVALID_OPT	"invalid option -- '%s'"
#define E_UNKNOWN_OPT	"unrecognized option '%s'"
#define E_UNKNOWN_HOST	"unknown host"
#define E_UNKNOWN		"unknown error"
#define E_INVALID_VALUE	"invalid Value '%s'"
#define E_OUT_OF_RANGE	"out of range '%s'"

#define FLAG_HELP		(1 << 0)
#define FLAG_USAGE		(1 << 1)
#define FLAG_VERBOSE	(1 << 2)
#define FLAG_QUIET		(1 << 3)

#define ERR_INVALID_OPT		1
#define ERR_UNKNOWN_OPT		2
#define ERR_INVALID_VALUE	3
#define ERR_OUT_OF_RANGE	4
#define ERR_MISS_HOST		5
#define ERR_UNKNOWN_HOST	6

#define ICMP_PAYLOAD_SIZE	56
#define ICMP_PACKET_SIZE	(sizeof(struct icmphdr) + ICMP_PAYLOAD_SIZE)

extern int volatile	stop;

void		handler_error(int id_error, const char *arg);
int			parsing_ping(const int argc, const char *argv[], t_opts *opts);
void		findopt(const int argc, const char *argv[], t_opts *opts);
int			host_to_ipv4(const char *host, t_host *dst);
int			send_echo_request(const t_ping *ping, const uint16_t seq);
int			recv_echo_reply(t_packet *packet, const uint16_t seq, t_opts *opts);
void		calc_stats(t_stats *stats, double rtt);
void		init_signal(void);
const char	*icmp_get_message(uint8_t type, uint8_t code);

#endif
