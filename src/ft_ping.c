#include "ft_ping.h"

#include <stdlib.h>

int main(int argc, char *argv[])
{
	t_ping_opts	opts;
	t_host		host;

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
	printf("Host: %s\n", host.hostname);
	printf("IP: %s\n", host.ip_str);
	return (EXIT_SUCCESS);
}
