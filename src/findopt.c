#include "ft_ping.h"

#include <string.h>

typedef struct s_opt_def
{
	const char		*long_name;
	char			short_name;
	unsigned int	flag_bit;
}	t_opt_def;

static const t_opt_def	opt_defs[] = {
	{"help", '?', FLAG_HELP},
	{"usage", 0, FLAG_USAGE},
	{"verbose", 'v', FLAG_VERBOSE},
	{"count", 'c', 0},
	{"interval", 'i', 0},
	{"ttl", 0, 0},
	{"linger", 'W', 0},
	{"quiet", 'q', FLAG_QUIET},
};

/*
** brief: Parse a numeric option value and store it in t_opts.
**
** No-op if i is not a valued option index (count, interval, ttl, linger).
** Otherwise parses arg as an integer in 1..255 and advances opts->index.
**
** @param i     Index into opt_defs (3..6 are valued options).
** @param arg   Numeric argument string to parse.
** @param opts  Options structure updated on success or error.
**
** @return 0 on success or skip, 1 if the value is invalid or out of range.
*/
static int	set_opts(unsigned int i, const char *arg, t_opts *opts)
{
	char	*endptr;
	long	n;

	if (i < 3 || i > 6)
		return (0);

	n = strtol(arg, &endptr, 10);
	++opts->index;

	if (*endptr != '\0')
	{
		opts->error = ERR_INVALID_VALUE;
		opts->bad_opt = arg;
		return (1);
	}
	if (errno || n <= 0 || n > 255)
	{
		opts->error = ERR_OUT_OF_RANGE;
		opts->bad_opt = arg;
		return (1);
	}

	if (i == 3)
		opts->count = n;
	else if (i == 4)
		opts->interval = n;
	else if (i == 5)
		opts->ttl = n;
	else if (i == 6)
		opts->linger = n;

	return (0);
}

/*
** brief: Match argv[opts->index] as a long option and apply it.
**
** Sets the matching flag bit, then set_opts() for valued options
** (--count, --interval, --ttl, --linger).
**
** @param argv  Argument vector from main.
** @param opts  Options structure updated on match or error.
**
** @return 0 on match, -1 if unrecognized or the option value is invalid.
*/
static int	match_long_opt(const char *argv[], t_opts *opts)
{
	unsigned int	total_opt = sizeof(opt_defs) / sizeof(t_opt_def);
	unsigned int	i = 0;

	while (i < total_opt)
	{
		if (strcmp(argv[opts->index] + 2, opt_defs[i].long_name) == 0)
		{
			opts->flags |= opt_defs[i].flag_bit;
			if (set_opts(i, argv[opts->index + 1], opts) != 0)
				return (-1);
			return (0);
		}
		i++;
	}
	opts->error = ERR_UNKNOWN_OPT;
	return (-1);
}

/*
** brief: Match argv[opts->index] as a short-option cluster and apply it.
**
** Sets each matching flag bit, then set_opts() for valued letters
** (-c, -i, -W).
**
** @param argv  Argument vector from main.
** @param opts  Options structure updated on match or error.
**
** @return 0 on match, -1 if a letter is invalid or a value is invalid.
*/
static int	match_short_opts(const char *argv[], t_opts *opts)
{
	unsigned int	i;
	unsigned int	j;
	unsigned int	total_opt = sizeof(opt_defs) / sizeof(t_opt_def);
	const char		*arg = argv[opts->index] + 1;

	j = 0;
	while (arg[j])
	{
		i = 0;
		while (i < total_opt)
		{
			if (opt_defs[i].short_name && arg[j] == opt_defs[i].short_name)
			{
				opts->flags |= opt_defs[i].flag_bit;
				if (set_opts(i, argv[opts->index + 1], opts) != 0)
					return (-1);
				break ;
			}
			i++;
		}
		if (i >= total_opt)
		{
			opts->error = ERR_INVALID_OPT;
			opts->bad_opt = (char *)&arg[j];
			return (-1);
		}
		j++;
	}
	return (0);
}

/*
** brief: Scan argv for short/long options and fill t_opts.
**
** Does not initialize defaults (see init_opts). Starts at opts->index,
** records the last non-option operand in opts->host_i.
**
** @param argc  Argument count from main.
** @param argv  Argument vector from main.
** @param opts  Options structure to fill (must be non-NULL).
**
** @return void
*/
void	findopt(const int argc, const char *argv[], t_opts *opts)
{
	opts->host_i = 1;
	while (opts->index < argc)
	{
		if (argv[opts->index][0] == '-' && argv[opts->index][1] == '-')
		{
			if (match_long_opt(argv, opts) < 0)
			{
				opts->bad_opt = argv[opts->index];
				return ;
			}
		}
		else if (argv[opts->index][0] == '-')
		{
			if (match_short_opts(argv, opts) < 0)
				return ;
		}
		else
			opts->host_i = opts->index;
		++opts->index;
	}
}
