#include "ft_ping.h"
#include <math.h>

void    print_start(const t_ping *ping)
{
	printf("PING %s (%s): ", ping->host.hostname, ping->host.ip_str);
    printf("%d data bytes", ICMP_PAYLOAD_SIZE);
    if (ping->opts.flags & FLAG_VERBOSE)
        printf(", id 0x%x = %d", ping->packet.id, ping->packet.id);
    printf("\n");
}

void    print_request(const t_packet *packet, const uint16_t seq, const char *addrstr)
{
    printf("%ld bytes from %s: ", packet->size, addrstr);
    printf("icmp_seq=%d ", seq);
    printf("ttl=%d ", packet->ttl); // ?? problem ttl
    printf("time=%.3f ms\n", packet->rtt);

}

void    print_stats(const t_stats *stats, const char *hostname)
{
    double  avg = stats->tsum / stats->nb_ping;
    double  stddev = sqrt(stats->tsumsq / stats->nb_ping - avg * avg);

    printf("--- %s ping statistics ---\n", hostname);
	printf("%ld packets transmitted, ", stats->nb_ping);
    printf("? packets received, "); // ??
    printf("?%% packet loss\n"); // ??
	printf("round-trip min/avg/max/stddev = %.3f/%.3f/%.3f/%.3f ms\n", \
        stats->tmin, avg, stats->tmax, stddev);
}

/*
** brief: Print a ping error message prefixed with "ping: " and a help hint.
**
** @param error  printf-style format string for the error message.
** @param ...    Optional format argument (typically a bad option string).
**
** @return void
*/
void print_error(const char *error, ...)
{
	va_list args;

	va_start(args, error);
	printf("ping: ");
	printf(error, va_arg(args, const char *));
	printf("\n");
	printf("Try 'ping --help' or 'ping -?' for more information.\n");
	va_end(args);
}