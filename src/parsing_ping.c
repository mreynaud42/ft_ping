#include <stdarg.h>
#include "ft_ping.h"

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

void print_usage()
{
	printf("Usage: ping [-v?] [--verbose] [--help] [--usage] HOST ...\n");
	printf("Try 'ping --help' or 'ping -?' for more information.\n");
}

void print_help()
{
	printf("Usage: ping [OPTION...] HOST ...\n");
	printf("Send ICMP ECHO_REQUEST packets to network hosts.\n");
	printf("\n");
	printf("Options controlling ICMP request types:\n");
	printf("\n");
	printf("Options valid for --echo requests:\n");
	printf("\t-?, --help \t give this help list\n");
	printf("\t    --usage \t give a short usage message\n");
	printf("\n");
	printf("Options valid for all request types:\n");
	printf("\t-v, --verbose \t verbose output\n");
}

int parsing_ping(int argc, char *argv[], t_ping_opts *opts)
{
	if (argc < 2)
	{
		print_error(E_MISS_HOST);
		return (-1);
	}

	findopt(argc, argv, opts);

	if (opts->error == ERR_INVALID_OPT)
	{
		print_error(E_INVALID_OPT, opts->bad_opt);
		return (-1);
	}
	else if (opts->error == ERR_UNKNOWN_OPT)
	{
		print_error(E_UNKNOWN_OPT, opts->bad_opt);
		return (-1);
	}
	else if (opts->flags & FLAG_HELP)
	{
		print_help();
		return (-1);
	}
	else if (opts->flags & FLAG_USAGE)
	{
		print_usage();
		return (-1);
	}
	else if (opts->optind >= argc)
	{
		print_error(E_MISS_HOST);
		return (-1);
	}
	return (0);
}
