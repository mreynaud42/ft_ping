#ifndef PRINT_PING_H
# define PRINT_PING_H

#include "struct_ping.h"

#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>

void	print_start(const t_ping *ping);
void	print_request(const t_packet *packet, const uint16_t seq, const char *addrstr);
void	print_stats(const t_stats *stats, const char *hostname);
void	print_error(const char *error, ...);
int		print_icmp(const unsigned char *buf, ssize_t n, t_ping *ping);

#endif
