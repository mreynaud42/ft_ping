
#include "ft_ping.h"

void calc_stats(t_stats *stats, double rtt)
{
    if (stats->tmin == 0 || stats->tmin > rtt)
        stats->tmin = rtt;
    if (stats->tmax == 0 || stats->tmax < rtt)
        stats->tmax = rtt;
    stats->tsum += rtt;
    stats->tsumsq += rtt * rtt;
}
