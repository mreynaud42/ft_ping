
#include "ft_ping.h"

int main(int argc, char *argv[])
{
	t_ping_opts opts;

	parsing_ping(argc, argv, &opts);

	return (0);
}