/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:27:47 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/14 11:29:33 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	get_lock_order(t_coder *coder, int *lo, int *hi)
{
	int	tmp;

	*lo = coder->left_dongle_index;
	*hi = coder->right_dongle_index;
	if (*lo > *hi)
	{
		tmp = *lo;
		*lo = *hi;
		*hi = tmp;
	}
}

void	release_dongles(t_coder *coder)
{
	long	now;
	int		lo;
	int		hi;

	get_lock_order(coder, &lo, &hi);
	pthread_mutex_lock(&coder->sim->dongles[lo].mutex);
	pthread_mutex_lock(&coder->sim->dongles[hi].mutex);
	now = get_time_now(coder);
	coder->sim->dongles[coder->left_dongle_index].holder_id = -1;
	coder->sim->dongles[coder->right_dongle_index].holder_id = -1;
	coder->sim->dongles[coder->left_dongle_index].next_available_time_ms
		= now + coder->config->dongle_cooldown;
	coder->sim->dongles[coder->right_dongle_index].next_available_time_ms
		= now + coder->config->dongle_cooldown;
	pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
	pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
}

static void	log_and_set(t_coder *coder)
{
	pthread_mutex_lock(&coder->sim->stop_mutex);
	coder->is_working = 1;
	coder->last_compile_start_ms = get_time_now(coder);
	pthread_mutex_unlock(&coder->sim->stop_mutex);
	pthread_mutex_lock(&coder->sim->print_mutex);
	printf("%ld Coder %d has taken a dongle\n", get_time_now(coder), coder->id);
	printf("%ld Coder %d has taken a dongle\n", get_time_now(coder), coder->id);
	pthread_mutex_unlock(&coder->sim->print_mutex);
}

int	take_dongles_and_log(t_coder *coder)
{
	long	priority;
	int		lo;
	int		hi;

	get_lock_order(coder, &lo, &hi);
	if (coder->config->scheduler[0] == 'e')
		priority
			= coder->last_compile_start_ms + coder->config->time_to_burnout;
	else
		priority = get_time_now(coder);
	pthread_mutex_lock(&coder->sim->dongles[lo].mutex);
	pthread_mutex_lock(&coder->sim->dongles[hi].mutex);
	heap_push(&coder->sim->dongles[lo], coder->id, priority);
	heap_push(&coder->sim->dongles[hi], coder->id, priority);
	pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
	pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
	if (!wait_for_dongles(coder, lo, hi))
		return (0);
	log_and_set(coder);
	return (1);
}
