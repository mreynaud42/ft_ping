#include "ft_ping.h"

#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	t_ping_opts	opts;
	t_host		host;
	int			sockfd;
	uint16_t	id;
	double		rtt_ms;
	int			ttl;

	if (parsing_ping(argc, argv, &opts) < 0)
	{
		if (opts.flags & (FLAG_HELP | FLAG_USAGE))
			return (0);
		return (EXIT_FAILURE);
	}
	if (host_to_ipv4(argv[opts.optind], &host) < 0)
	{
		print_error(E_UNKNOWN_HOST);
		return (EXIT_FAILURE);
	}
	sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (sockfd < 0)
	{
		perror("ping: socket");
		return (EXIT_FAILURE);
	}
	id = getpid() & 0xFFFF;
	if (send_echo_request(sockfd, &host, id, 1) < 0)
	{
		perror("ping: sendto");
		close(sockfd);
		return (EXIT_FAILURE);
	}
	if (recv_echo_reply(sockfd, id, 1, &rtt_ms, &ttl) < 0)
	{
		perror("ping: recvfrom");
		close(sockfd);
		return (EXIT_FAILURE);
	}
	printf("64 bytes from %s: icmp_seq=1 ttl=%d time=%.3f ms\n",
		host.ip_str, ttl, rtt_ms);
	close(sockfd);
	return (EXIT_SUCCESS);
}
