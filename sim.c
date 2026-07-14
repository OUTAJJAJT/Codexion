/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:41:11 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/14 09:32:45 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	cleanup_sim(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_mutex_destroy(&sim->dongles[i].mutex);
		free(sim->dongles[i].heap);
		i++;
	}
	pthread_mutex_destroy(&sim->print_mutex);
	pthread_mutex_destroy(&sim->stop_mutex);
	free(sim->coders);
	free(sim->dongles);
	free(sim->coder_threads);
	free(sim->config.scheduler);
}

static void	run_threads(t_simulation *sim)
{
	int	i;

	pthread_create(&sim->monitor_thread, NULL, monitor_routine, sim);
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_create(&sim->coder_threads[i], NULL, coder_routine,
			&sim->coders[i]);
		i++;
	}
	i = 0;
	while (i < sim->config.number_of_coders)
	{
		pthread_join(sim->coder_threads[i], NULL);
		i++;
	}
	pthread_join(sim->monitor_thread, NULL);
}

void	start_simulation(t_simulation *sim)
{
	init_simulation(sim);
	if (sim->config.number_of_coders == 1)
		return (single_coder(sim));
	run_threads(sim);
	cleanup_sim(sim);
}
