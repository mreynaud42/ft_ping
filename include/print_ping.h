
#ifndef PRINT_PING_H
# define PRINT_PING_H

#include <string.h>
#include <stdio.h>
#include <stdarg.h>

void	print_start(const t_ping *ping);
void	print_request(const t_packet *packet, const uint16_t seq, const char *addrstr);
void	print_stats(const t_stats *stats, const char *hostname);
void	print_error(const char *error, ...);
void	print_icmp(const unsigned char *buf, ssize_t n);

#endif
