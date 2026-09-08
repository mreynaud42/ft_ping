#include "ft_ping.h"

typedef struct s_opt_def
{
	const char		*long_name;
	char			short_name;
	unsigned int	flag_bit;
}	t_opt_def;

static const t_opt_def	g_opt_defs[] = {
	{"help", '?', FLAG_HELP},
	{"usage", 0, FLAG_USAGE},
	{"verbose", 'v', FLAG_VERBOSE},
	{NULL, 0, 0}
};

/*
** brief: Match a long option name and set the corresponding flag bit.
**
** @param arg   Long option name without the leading "--".
** @param opts  Options structure updated on match or error.
**
** @return 0 on match, -1 if the option is unrecognized (sets ERR_UNKNOWN_OPT).
*/
static int	match_long_opt(const char *arg, t_ping_opts *opts)
{
	int	i;

	i = 0;
	while (g_opt_defs[i].flag_bit)
	{
		if (strcmp(arg, g_opt_defs[i].long_name) == 0)
		{
			opts->flags |= g_opt_defs[i].flag_bit;
			return (0);
		}
		i++;
	}
	opts->error = ERR_UNKNOWN_OPT;
	return (-1);
}

/*
** brief: Match one or more short option letters and set the flag bits.
**
** @param arg   Short option cluster without the leading "-".
** @param opts  Options structure updated on match or error.
**
** @return 0 on match, -1 if a letter is invalid (sets ERR_INVALID_OPT).
*/
static int	match_short_opts(const char *arg, t_ping_opts *opts)
{
	int	i;
	int	j;

	j = 0;
	while (arg[j])
	{
		i = 0;
		while (g_opt_defs[i].flag_bit)
		{
			if (g_opt_defs[i].short_name && arg[j] == g_opt_defs[i].short_name)
			{
				opts->flags |= g_opt_defs[i].flag_bit;
				break ;
			}
			i++;
		}
		if (!g_opt_defs[i].flag_bit)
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
** brief: Scan argv for short/long options and fill t_ping_opts.
**
** @param argc  Argument count from main.
** @param argv  Argument vector from main.
** @param opts  Options structure to initialize and fill (must be non-NULL).
**
** @return void
*/
void	findopt(int argc, char *argv[], t_ping_opts *opts)
{
	int	i;

	if (!opts)
		return ;
	memset(opts, 0, sizeof(*opts));
	opts->optind = 1;
	i = 1;
	while (i < argc)
	{
		if (argv[i][0] == '-' && argv[i][1] == '-')
		{
			if (match_long_opt(argv[i] + 2, opts) < 0)
			{
				opts->bad_opt = argv[i];
				return ;
			}
		}
		else if (argv[i][0] == '-')
		{
			if (match_short_opts(argv[i] + 1, opts) < 0)
				return ;
		}
		else
			opts->optind = i;
		i++;
	}
}
