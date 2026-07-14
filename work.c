/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   work.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/11 13:30:25 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/13 18:32:01 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	top_is_blocked(t_coder *coder, int dongle_idx)
{
	t_waitnode	*top;
	int			top_id;
	int			other;

	top = heap_peek_min(&coder->sim->dongles[dongle_idx]);
	if (!top || top->coder_id == coder->id)
		return (0);
	top_id = top->coder_id - 1;
	other = coder->sim->coders[top_id].left_dongle_index;
	if (other == dongle_idx)
		other = coder->sim->coders[top_id].right_dongle_index;
	return (coder->sim->dongles[other].holder_id != -1
		|| coder->sim->coders[top_id].is_working);
}

static int	can_acquire(t_coder *coder, int lo, int hi)
{
	t_waitnode	*tl;
	t_waitnode	*th;
	long		now;

	now = get_time_now(coder);
	if (coder->sim->dongles[lo].holder_id != -1
		|| coder->sim->dongles[hi].holder_id != -1)
		return (0);
	if (now < coder->sim->dongles[lo].next_available_time_ms
		|| now < coder->sim->dongles[hi].next_available_time_ms)
		return (0);
	tl = heap_peek_min(&coder->sim->dongles[lo]);
	th = heap_peek_min(&coder->sim->dongles[hi]);
	if (!tl || (tl->coder_id != coder->id && !top_is_blocked(coder, lo)))
		return (0);
	if (!th || (th->coder_id != coder->id && !top_is_blocked(coder, hi)))
		return (0);
	return (1);
}

static int	cancel_wait(t_coder *coder, int lo, int hi)
{
	pthread_mutex_lock(&coder->sim->dongles[lo].mutex);
	pthread_mutex_lock(&coder->sim->dongles[hi].mutex);
	heap_remove(&coder->sim->dongles[lo], coder->id);
	heap_remove(&coder->sim->dongles[hi], coder->id);
	pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
	pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
	return (0);
}

int	wait_for_dongles(t_coder *coder, int lo, int hi)
{
	while (1)
	{
		if (is_stopped(coder))
			return (cancel_wait(coder, lo, hi));
		pthread_mutex_lock(&coder->sim->dongles[lo].mutex);
		pthread_mutex_lock(&coder->sim->dongles[hi].mutex);
		if (can_acquire(coder, lo, hi))
			break ;
		pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
		pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
		usleep(5);
	}
	heap_remove(&coder->sim->dongles[lo], coder->id);
	heap_remove(&coder->sim->dongles[hi], coder->id);
	coder->sim->dongles[coder->left_dongle_index].holder_id = coder->id;
	coder->sim->dongles[coder->right_dongle_index].holder_id = coder->id;
	pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
	pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
	return (1);
}

void	perform_work_cycle(t_coder *coder)
{
	if (!is_stopped(coder))
	{
		pthread_mutex_lock(&coder->sim->print_mutex);
		printf("%ld Coder %d is compiling\n", get_time_now(coder), coder->id);
		pthread_mutex_unlock(&coder->sim->print_mutex);
		usleep(coder->config->time_to_compile * 1000);
	}
	release_dongles(coder);
	if (!is_stopped(coder))
	{
		pthread_mutex_lock(&coder->sim->print_mutex);
		printf("%ld Coder %d is debugging\n", get_time_now(coder), coder->id);
		pthread_mutex_unlock(&coder->sim->print_mutex);
		usleep(coder->config->time_to_debug * 1000);
	}
	if (!is_stopped(coder))
	{
		pthread_mutex_lock(&coder->sim->print_mutex);
		printf("%ld Coder %d is refactoring\n", get_time_now(coder), coder->id);
		pthread_mutex_unlock(&coder->sim->print_mutex);
		usleep(coder->config->time_to_refactor * 1000);
	}
}
