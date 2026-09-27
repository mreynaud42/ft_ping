
#ifndef FT_PING_H
# define FT_PING_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <netinet/in.h>

#define E_MISS_HOST		"missing host operand"
#define E_INVALID_OPT	"invalid option -- '%s'"
#define E_UNKNOWN_OPT	"unrecognized option '%s'"
#define E_UNKNOWN_HOST	"unknown host"

#define FLAG_HELP		1 << 0
#define FLAG_USAGE		1 << 1
#define FLAG_VERBOSE	1 << 2

#define ERR_INVALID_OPT	1
#define ERR_UNKNOWN_OPT	2

typedef struct s_ping_opts
{
	int		flags;
	int		error;
	int		optind;
	char	*bad_opt;
}	t_ping_opts;

typedef struct s_host
{
	const char			*hostname;
	char				ip_str[INET_ADDRSTRLEN];
	struct sockaddr_in	addr;
}	t_host;

void		print_error(const char *error, ...);
int			parsing_ping(int argc, char *argv[], t_ping_opts *opts);
void		findopt(int argc, char *argv[], t_ping_opts *opts);
int			host_to_ipv4(const char *host, t_host *dst);
int			send_echo_request(int sockfd, const t_host *host, uint16_t id, uint16_t seq);
int			recv_echo_reply(int sockfd, uint16_t id, uint16_t seq, double *rtt_ms, int *ttl);

#endif
