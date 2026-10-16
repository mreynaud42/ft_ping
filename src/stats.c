
#include "ft_ping.h"

/*
** brief: Fold one RTT sample into running min/max/sum/sum-of-squares.
**
** @param stats  Statistics accumulator to update.
** @param rtt    Round-trip time in milliseconds.
**
** @return void
*/
void calc_stats(t_stats *stats, double rtt)
{
    if (stats->tmin == 0 || stats->tmin > rtt)
        stats->tmin = rtt;
    if (stats->tmax == 0 || stats->tmax < rtt)
        stats->tmax = rtt;
    stats->tsum += rtt;
    stats->tsumsq += rtt * rtt;
}
