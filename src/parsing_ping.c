
#include <stdarg.h>
#include <stdbool.h>
#include "ft_ping.h"

void print_error(const char *error, ...)
{
	va_list args;
    va_start(args, error);
	
	printf("ping: ");
	vprintf(error, args);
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

char findopt_short(const char *s, int *flags) {
	if (!s || !s[0] || !s[1]) {
		return 0;
	} else if (s[0] != '-' || s[1] == '-') {
		return 0;
	}

	s++;
	while (*s)
	{
		if (*s == 'v') {
			*flags |= FLAG_VERBOSE;
		} else if (*s == '?') {
			*flags |= FLAG_HELP;
		} else {
			return *s;
		}
		s++;
	}
	return 0;
}

const char *findopt_long(const char *s, int *flags)
{
	if (!s || !s[0] || !s[1]) {
		return NULL;
	} else if (s[0] != '-' || s[1] != '-') {
		return NULL;
	}

	s = s + 2;
	if (strcmp(s, "verbose") == 0) {
		*flags |= FLAG_VERBOSE;
	} else if (strcmp(s, "help") == 0) {
		*flags |= FLAG_HELP;
	} else if (strcmp(s, "usage") == 0) {
		*flags |= FLAG_USAGE;
	} else {
		return s;
	}

	return NULL;
}

void parsing_ping(int argc, char *argv[])
{
	if (argc < 2) {
		print_error(E_MISS_HOST);
	}

	int	flags = 0;
	while (*argv)
	{
		if (findopt_short(*argv, &flags)) {
			print_error(E_INVALID_OPT, );
			return ; //error
		} else if (findopt_long(*argv, &flags)) {
			print_error(E_UNKNOWN_OPT, );
			return ; //error
		}
		argv++;
	}
	if (flags & FLAG_HELP) {
		print_help();
	} else if (flags & FLAG_USAGE) {
		print_usage();
	}
	return ;
}
