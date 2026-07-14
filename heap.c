/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:40:56 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/13 17:13:08 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	heap_less(t_waitnode *a, t_waitnode *b)
{
	if (a->priority != b->priority)
		return (a->priority < b->priority);
	return (a->seq < b->seq);
}

static void	heap_swap(t_dongle *d, int i, int j)
{
	t_waitnode	tmp;

	tmp = d->heap[i];
	d->heap[i] = d->heap[j];
	d->heap[j] = tmp;
}

void	heap_sift_up(t_dongle *d, int idx)
{
	int	parent;

	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (heap_less(&d->heap[idx], &d->heap[parent]))
		{
			heap_swap(d, idx, parent);
			idx = parent;
		}
		else
			break ;
	}
}

void	heap_sift_down(t_dongle *d, int idx)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		smallest = idx;
		if (left < d->heap_size && heap_less(&d->heap[left],
				&d->heap[smallest]))
			smallest = left;
		if (right < d->heap_size && heap_less(&d->heap[right],
				&d->heap[smallest]))
			smallest = right;
		if (smallest == idx)
			break ;
		heap_swap(d, idx, smallest);
		idx = smallest;
	}
}
