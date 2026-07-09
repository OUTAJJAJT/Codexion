/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:40:59 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/09 14:13:41 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_push(t_dongle *d, int coder_id, long priority)
{
	t_waitnode	node;

	if (d->heap_size >= d->heap_cap)
		return (0);
	node.coder_id = coder_id;
	node.priority = priority;
	node.seq = d->next_seq++;
	d->heap[d->heap_size] = node;
	heap_sift_up(d, d->heap_size);
	d->heap_size++;
	return (1);
}

t_waitnode	*heap_peek_min(t_dongle *d)
{
	if (d->heap_size == 0)
		return (NULL);
	return (&d->heap[0]);
}

int	heap_pop_min(t_dongle *d)
{
	if (d->heap_size == 0)
		return (0);
	d->heap_size--;
	if (d->heap_size > 0)
	{
		d->heap[0] = d->heap[d->heap_size];
		heap_sift_down(d, 0);
	}
	return (1);
}

int	heap_remove(t_dongle *d, int coder_id)
{
	int	i;

	if (d->heap_size == 0)
		return (0);
	i = 0;
	while (i < d->heap_size && d->heap[i].coder_id != coder_id)
		i++;
	if (i == d->heap_size)
		return (0);
	d->heap_size--;
	if (i < d->heap_size)
	{
		d->heap[i] = d->heap[d->heap_size];
		heap_sift_down(d, i);
		heap_sift_up(d, i);
	}
	return (1);
}
