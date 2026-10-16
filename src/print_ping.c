#include "ft_ping.h"
#include <math.h>

/*
** brief: Print the opening PING line (host, address, payload size).
**
** With FLAG_VERBOSE, also prints the ICMP identifier in hex and decimal.
**
** @param ping  Session state (host, payload size, optional id).
**
** @return void
*/
void    print_start(const t_ping *ping)
{
	printf("PING %s (%s): ", ping->host.hostname, ping->host.ip_str);
    printf("%d data bytes", ICMP_PAYLOAD_SIZE);
    if (ping->opts.flags & FLAG_VERBOSE)
        printf(", id 0x%x = %d", ping->packet.id, ping->packet.id);
    printf("\n");
}

/*
** brief: Print one Echo Reply line (size, address, seq, ttl, rtt).
**
** @param packet   Reply packet (size, ttl, rtt).
** @param seq      ICMP sequence number of the reply.
** @param addrstr  Source address string of the reply.
**
** @return void
*/
void    print_request(const t_packet *packet, const uint16_t seq, const char *addrstr)
{
    printf("%ld bytes from %s: ", packet->size, addrstr);
    printf("icmp_seq=%d ", seq);
    printf("ttl=%d ", packet->ttl);
    printf("time=%.3f ms\n", packet->rtt);

}

/*
** brief: Print the final ping statistics for hostname.
**
** Shows packets transmitted/received, loss, and min/avg/max/stddev
** when at least one reply was received.
**
** @param stats     Accumulated RTT and packet counts.
** @param hostname  Target hostname printed in the header.
**
** @return void
*/
void    print_stats(const t_stats *stats, const char *hostname)
{
    double  avg = stats->tsum / stats->nb_packet;
    double  stddev = sqrt(stats->tsumsq / stats->nb_packet - avg * avg);
    size_t  nb_packet_recv = stats->nb_packet - stats->nb_packet_not_recv;
    double  packet_loss = 0;
    if (stats->nb_packet != 0)
        packet_loss = (double)stats->nb_packet_not_recv / stats->nb_packet * 100;

    printf("--- %s ping statistics ---\n", hostname);
	printf("%ld packets transmitted, ", stats->nb_packet);
    printf("%ld packets received, ", nb_packet_recv);
    printf("%.0f%% packet loss\n", packet_loss);
    if (nb_packet_recv != 0)
	    printf("round-trip min/avg/max/stddev = %.3f/%.3f/%.3f/%.3f ms\n", \
            stats->tmin, avg, stats->tmax, stddev);
}

