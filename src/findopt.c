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
	opts->error = 1;
	opts->bad_opt = (char *)arg;
	return (-1);
}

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
			opts->error = 1;
			opts->bad_opt = (char *)&arg[j];
			return (-1);
		}
		j++;
	}
	return (0);
}

void	findopt(int argc, char *argv[], t_ping_opts *opts)
{
	int	i;

	if (!opts)
		return ;
	opts->flags = 0;
	opts->error = 0;
	opts->optind = 1;
	opts->bad_opt = NULL;
	i = 1;
	while (i < argc)
	{
		if (strcmp(argv[i], "--") == 0)
			;
		else if (argv[i][0] != '-' || argv[i][1] == '\0')
			;
		else if (argv[i][1] == '-')
		{
			if (match_long_opt(argv[i] + 2, opts) < 0)
				return ;
		}
		else if (match_short_opts(argv[i] + 1, opts) < 0)
			return ;
		i++;
	}
	opts->optind = i;
}
