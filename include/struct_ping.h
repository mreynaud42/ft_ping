#ifndef STRUCT_PING_H
# define STRUCT_PING_H

#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <netinet/ip_icmp.h>
#include <stddef.h>
#include <stdint.h>

typedef struct s_ping_opts
{
	int				index;
	int				flags;
	int				error;
	int				host_i;
	const char		*bad_opt;
	unsigned int	count;
	unsigned int	interval;
	unsigned int	ttl;
	unsigned int	linger;
}	t_opts;

typedef struct s_host
{
	const char			*hostname;
	char				ip_str[INET_ADDRSTRLEN];
	struct sockaddr_in	addr;
}	t_host;

typedef struct s_packet
{
	int			fd;
	uint16_t	id;
	size_t		size;
	double		rtt;
	int			ttl;
}	t_packet;

typedef struct s_stats
{
	size_t	nb_packet;
	size_t	nb_packet_recv;
	size_t	nb_packet_icmp;
	double	tmin;
	double	tmax;
	double	tsum;
	double	tsumsq;
}	t_stats;

typedef struct s_ping
{
	t_opts		opts;
	t_host		host;
	t_packet	packet;
	t_stats		stats;
}	t_ping;

#endif
