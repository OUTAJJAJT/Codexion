/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 18:15:10 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/14 11:37:45 by hiouzddo         ###   ########.fr       */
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

static long	ft_atol(const char *str)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	if (*str == '+')
		str++;
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		str++;
	}
	return (result * sign);
}

static void	validate_args(char **params)
{
	int (i), (num);
	i = 0;
	while (i < 6)
	{
		if (!is_valid_number(params[i]))
		{
			printf("ERROR: the params are wrong\n");
			ft_error();
		}
		num = atoi(params[i]);
		if (num <= 0)
		{
			printf("ERROR: the number of coder or time params are wrong, \
number of coder must be greater than 1 or equal and the time params \
must be greater than 0\n");
			ft_error();
		}
		i++;
	}
	num = atoi(params[6]);
	if (num < 0)
	{
		printf("ERROR: number dongle_cooldown must be greater than 0\n");
		ft_error();
	}
}

static void	fill_config(char **params, t_config *cfg)
{
	long	n;
	int		i;

	i = 0;
	while (i < 7)
	{
		n = ft_atol(params[i]);
		if (n > INT_MAX || n < INT_MIN)
		{
			printf("ERROR: the number is out of range\n");
			ft_error();
		}
		i++;
	}
	i = 0;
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
	if (strcmp(params[7], "fifo") != 0 && strcmp(params[7], "edf") != 0)
	{
		printf("ERROR: the scheduler are wrong\n");
		ft_error();
	}
	validate_args(params);
	fill_config(params, cfg);
}
