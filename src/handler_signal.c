#include "ft_ping.h"

#include <string.h>

int volatile	stop = 0;

/*
** brief: SIGINT handler: set the global stop flag.
**
** @param sig  Signal number (unused).
**
** @return void
*/
static void	handle_sigint(int sig)
{
	(void)sig;
	stop = 1;
}

/*
** brief: Install handle_sigint as the SIGINT action.
**
** @return void
*/
void	init_signal(void)
{
	struct sigaction	sa;

	bzero(&sa, sizeof(sa));
	sa.sa_handler = handle_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
}
