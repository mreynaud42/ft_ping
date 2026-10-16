#include "ft_ping.h"

#include <stdlib.h>
#include <unistd.h>

extern int volatile stop;

static int ft_ping(t_ping *ping)
{
	uint16_t	seq;
	int			status;
	double		time_sleep;

	ping->packet.id = getpid() & 0xFFFF;
	ping->packet.fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (ping->packet.fd < 0)
	{
		perror("ping: socket");
		return (EXIT_FAILURE);
	}
	print_start(ping);

	init_signal();
	
	while ((!ping->opts.count || ping->stats.nb_packet < ping->opts.count) && stop == 0)
	{
		seq = (uint16_t)ping->stats.nb_packet;
		if (send_echo_request(ping, seq) < 0)
		{
			perror("ping: sendto");
			close(ping->packet.fd);
			return (EXIT_FAILURE);
		}
		ping->stats.nb_packet++;
		if (ping->stats.nb_packet == ping->opts.count)
			ping->opts.interval += ping->opts.linger;
		status = recv_echo_reply(&ping->packet, seq, &ping->opts);
		if (status < 0)
		{
			ping->stats.nb_packet_not_recv++;
			if (stop)
				break ;
			else if (status == -2)
				continue ;
			perror("ping: recvfrom");
			close(ping->packet.fd);
			return (EXIT_FAILURE);
		}
		if (!(ping->opts.flags & FLAG_QUIET))
			print_request(&ping->packet, seq, ping->host.ip_str);
		calc_stats(&ping->stats, ping->packet.rtt);
		time_sleep = (double)ping->opts.interval * 1000 - ping->packet.rtt;
		if (time_sleep > 0 && ping->stats.nb_packet != ping->opts.count)
			usleep(time_sleep * 1000);
	} 
	close(ping->packet.fd);
	return (EXIT_SUCCESS);
}

int main(const int argc, const char *argv[])
{
	t_ping	ping;

	bzero(&ping, sizeof(ping));

	if (parsing_ping(argc, argv, &ping.opts) < 0)
	{
		if (ping.opts.flags & (FLAG_HELP | FLAG_USAGE))
			return (EXIT_SUCCESS);
		return (EXIT_FAILURE);
	}

	if (host_to_ipv4(argv[ping.opts.host_i], &ping.host) < 0)
	{
		print_error(E_UNKNOWN_HOST);
		return (EXIT_FAILURE);
	}

	if (ft_ping(&ping) == EXIT_FAILURE)
		return (EXIT_FAILURE);

	print_stats(&ping.stats, ping.host.hostname);

	return (EXIT_SUCCESS);
}
