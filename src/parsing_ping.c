#include "ft_ping.h"

#include <stdio.h>

/*
** brief: Print a short usage line and a help hint.
**
** @return void
*/
static void	print_usage(void)
{
	printf("Usage: ping [-v?] [--verbose] [--help] [--usage] HOST ...\n");
	printf("Try 'ping --help' or 'ping -?' for more information.\n");
}

/*
** brief: Print the full help text listing supported options.
**
** @return void
*/
static void	print_help(void)
{
	printf("Usage: ping [OPTION...] HOST ...\n");
	printf("Send ICMP ECHO_REQUEST packets to network hosts.\n");
	printf("\n");
	printf("Options controlling ICMP request types:\n");
	printf("\n");
	printf("Options valid for all request types:\n");
	printf("\t-c, --count N \t\t stop after sending N packets\n");
	printf("\t-i, --interval N \t wait N seconds between sending each packet\n");
	printf("\t    --ttl N \t\t specify N as time-to-live\n");
	printf("\t-v, --verbose \t\t verbose output\n");
	printf("\t-W, --linger N \t\t N of seconds to wait for response\n");
	printf("\n");
	printf("Options valid for echo requests:\n");
	printf("\t-q, --quiet \t\t quiet output\n");
	printf("\t-?, --help \t\t give this help list\n");
	printf("\t    --usage \t\t give a short usage message\n");
}

/*
** brief: Set default option values on t_opts.
**
** interval = 1s, linger = 10s, ttl = 255.
**
** @param opts  Options structure to initialize (must be non-NULL).
**
** @return void
*/
static void	init_opts(t_opts *opts)
{
	opts->interval = 1;
	opts->linger = 10;
	opts->ttl = 255;
}

/*
** brief: Parse CLI arguments and validate that a host operand is present.
**
** @param argc  Argument count from main.
** @param argv  Argument vector from main.
** @param opts  Output options structure filled by findopt.
**
** @return 0 on success, -1 on missing host, bad option, help, or usage.
*/
int	parsing_ping(const int argc, const char *argv[], t_opts *opts)
{
	if (argc < 2)
	{
		handler_error(ERR_MISS_HOST, NULL);
		return (-1);
	}

	init_opts(opts);
	findopt(argc, argv, opts);

	if (opts->error)
	{
		handler_error(opts->error, opts->bad_opt);
		return (-1);
	}

	if (opts->flags & FLAG_HELP)
	{
		print_help();
		return (-1);
	}
	else if (opts->flags & FLAG_USAGE)
	{
		print_usage();
		return (-1);
	}
	else if (opts->host_i >= argc)
	{
		handler_error(ERR_MISS_HOST, NULL);
		return (-1);
	}
	return (0);
}
