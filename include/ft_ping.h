
#ifndef FT_PING_H
# define FT_PING_H

#include <stddef.h>
#include <string.h>
#include <stdio.h>

#define E_MISS_HOST		"missing host operand"
#define E_INVALID_OPT	"invalid option -- '%s'"
#define E_UNKNOWN_OPT	"unrecognized option '%s'"
#define E_UNKNOWN_HOST	"unknown host"

#define FLAG_HELP		1 << 0
#define FLAG_USAGE  	1 << 1
#define FLAG_VERBOSE	1 << 2

typedef struct s_ping_opts
{
	int	flags;
	int	error;
	int	optind;
	char	*bad_opt;
}	t_ping_opts;

void	parsing_ping(int argc, char *argv[], t_ping_opts *opts);
void	findopt(int argc, char *argv[], t_ping_opts *opts);

#endif