/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 18:15:10 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/08 11:14:30 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
	{
		if (*str < '0' || *str > '9')
			return (0);
		else
			str++;
	}
	return (1);
}

static void	check_scheduler(char *str)
{
	if (strcmp(str, "fifo") != 0 && strcmp(str, "edf") != 0)
	{
		printf("ERROR: the scheduler are wrong\n");
		ft_error();
	}
}

static void	validate_args(char **params)
{
	int (i), (num), (nm);
	i = 0;
	while (i < 7)
	{
		if (!is_valid_number(params[i]))
		{
			printf("ERROR: the params are wrong\n");
			ft_error();
		}
		nm = atoi(params[0]);
		if (nm < 1)
		{
			printf("ERROR: the number of coders must be greater than 1\n");
			ft_error();
		}
		num = atoi(params[i]);
		if (num < 0)
		{
			printf("ERROR: the time params must be greater than 0\n");
			ft_error();
		}
		i++;
	}
	check_scheduler(params[7]);
}

static void	fill_config(char **params, t_config *cfg)
{
	cfg->number_of_coders = atoi(params[0]);
	cfg->time_to_burnout = atoi(params[1]);
	cfg->time_to_compile = atoi(params[2]);
	cfg->time_to_debug = atoi(params[3]);
	cfg->time_to_refactor = atoi(params[4]);
	cfg->number_of_compiles_required = atoi(params[5]);
	cfg->dongle_cooldown = atoi(params[6]);
	cfg->scheduler = ft_strdup(params[7]);
}

void	parse_args(int argc, char **argv, t_config *cfg)
{
	char	**params;

	if (argc != 9)
	{
		printf("ERROR: the number of args is wrong\n");
		ft_error();
	}
	params = argv + 1;
	validate_args(params);
	fill_config(params, cfg);
}
