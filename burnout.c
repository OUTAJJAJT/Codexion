/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   burnout.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:42:14 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/13 18:25:08 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_burned(t_simulation *sim, int i)
{
	long	elapsed;

	if (sim->coders[i].is_working)
		return (0);
	elapsed = get_time_now(&sim->coders[i])
		- sim->coders[i].last_compile_start_ms;
	if (elapsed < sim->config.time_to_burnout)
		return (0);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_mutex);
	pthread_mutex_lock(&sim->print_mutex);
	printf("%ld Coder %d burned out\n", get_time_now(&sim->coders[i]),
		sim->coders[i].id);
	pthread_mutex_unlock(&sim->print_mutex);
	return (1);
}

void	check_burnout(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_lock(&sim->stop_mutex);
		if (sim->coders[i].compile_count
			< sim->config.number_of_compiles_required
			&& sim->stop == 0 && is_burned(sim, i))
			return ;
		pthread_mutex_unlock(&sim->stop_mutex);
		i++;
	}
}
