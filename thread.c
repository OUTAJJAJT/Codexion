/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:41:15 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/08 11:41:16 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_now(t_coder *coder)
{
	struct timeval	now;

	gettimeofday(&now, NULL);
	return ((now.tv_sec * 1000) + (now.tv_usec / 1000)
		- coder->sim->start_time_ms);
}

int	is_stopped(t_coder *coder)
{
	int	stopped;

	pthread_mutex_lock(&coder->sim->stop_mutex);
	stopped = coder->sim->stop;
	pthread_mutex_unlock(&coder->sim->stop_mutex);
	return (stopped);
}

void	*monitor_routine(void *arg)
{
	t_simulation	*sim;
	int				i;
	int				all_done;

	sim = (t_simulation *)arg;
	while (1)
	{
		all_done = 1;
		pthread_mutex_lock(&sim->stop_mutex);
		i = 0;
		while (i < sim->config.number_of_coders)
			if (sim->coders[i++].compile_count
				< sim->config.number_of_compiles_required)
				all_done = 0;
		if (all_done || sim->stop)
			sim->stop = 1;
		pthread_mutex_unlock(&sim->stop_mutex);
		if (all_done || sim->stop)
			break ;
		check_burnout(sim);
		usleep(100);
	}
	return (NULL);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	int		require;

	coder = (t_coder *)arg;
	require = coder->config->number_of_compiles_required;
	while (coder->compile_count < require && !is_stopped(coder))
	{
		if (!take_dongles_and_log(coder))
			break ;
		perform_work_cycle(coder);
		if (is_stopped(coder))
			break ;
		pthread_mutex_lock(&coder->sim->stop_mutex);
		coder->is_working = 0;
		coder->compile_count++;
		pthread_mutex_unlock(&coder->sim->stop_mutex);
	}
	return (NULL);
}
