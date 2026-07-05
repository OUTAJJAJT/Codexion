#include "codexion.h"

static int	is_valid_number(char *str)
{
	if (!str || !*str)
		return (0);
	if (*str == '-')
		return (0);
	if (*str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
		if (*str < '0' || *str > '9')
			return (0);
		else
			str++;
	return (1);
}

static int	check_scheduler(char *str)
{
	return (ft_strcmp(str, "fifo") == 0 || ft_strcmp(str, "edf") == 0);
}

static void	validate_args(char **params)
{
	int	i;
	int	num;

	i = 0;
	while (i < 7)
	{
		if (!is_valid_number(params[i]))
			ft_error();
		num = ft_atoi(params[i]);
		if (num < 1)
			ft_error();
		i++;
	}
	if (!check_scheduler(params[7]))
		ft_error();
}

static void	fill_config(char **params, t_config *cfg)
{
	cfg->number_of_coders = ft_atoi(params[0]);
	cfg->time_to_burnout = ft_atoi(params[1]);
	cfg->time_to_compile = ft_atoi(params[2]);
	cfg->time_to_debug = ft_atoi(params[3]);
	cfg->time_to_refactor = ft_atoi(params[4]);
	cfg->number_of_compiles_required = ft_atoi(params[5]);
	cfg->dongle_cooldown = ft_atoi(params[6]);
	cfg->scheduler = ft_strdup(params[7]);
}

void	parse_args(int argc, char **argv, t_config *cfg)
{
	char	**params;

	if (argc != 9)
		ft_error();
	params = argv + 1;
	validate_args(params);
	fill_config(params, cfg);
}
