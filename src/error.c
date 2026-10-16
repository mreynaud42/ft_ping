
#include "ft_ping.h"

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
	dprintf(stderr, "ping: ");
	dprintf(stderr, error, va_arg(args, const char *));
	dprintf(stderr, "\n");
	dprintf(stderr, "Try 'ping --help' or 'ping -?' for more information.\n");
	va_end(args);
}

void	handler_error(int id_error, const char *arg)
{
	if (id_error == ERR_INVALID_OPT)
		print_error(E_INVALID_OPT, arg);
	else if (id_error == ERR_UNKNOWN_OPT)
		print_error(E_UNKNOWN_OPT, arg);
	else if (id_error == ERR_INVALID_VALUE)
		print_error(E_INVALID_VALUE, arg);
	else if (id_error == ERR_OUT_OF_RANGE)
		print_error(E_OUT_OF_RANGE, arg);
	else if (id_error == ERR_MISS_HOST)
		print_error(E_MISS_HOST, arg);
	else
		print_error(E_UNKNOWN);
}