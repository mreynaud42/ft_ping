#include "ft_ping.h"

int volatile stop = 0;

void    handle_sigint(int sig)
{
    (void)sig;
    stop = 1;
}

void    init_signal()
{
    struct sigaction sa;

    bzero(&sa, sizeof(sa));
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

