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

static void	heap_sift_up(t_dongle *d, int idx)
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
			break;
	}
}

static void	heap_sift_down(t_dongle *d, int idx)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		smallest = idx;
		if (left < d->heap_size && heap_less(&d->heap[left], &d->heap[smallest]))
			smallest = left;
		if (right < d->heap_size && heap_less(&d->heap[right], &d->heap[smallest]))
			smallest = right;
		if (smallest == idx)
			break;
		heap_swap(d, idx, smallest);
		idx = smallest;
	}
}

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
