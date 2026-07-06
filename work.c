#include "codexion.h"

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

void	release_dongles(t_coder *coder)
{
	long	now;
	int		lo;
	int		hi;

	lo = coder->left_dongle_index;
	hi = coder->right_dongle_index;
	if (lo > hi)
	{
		int tmp = lo; lo = hi; hi = tmp;
	}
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

static int	both_free(t_coder *coder, int lo, int hi)
{
	long	now;

	now = get_time_now(coder);
	if (coder->sim->dongles[lo].holder_id != -1)
		return (0);
	if (coder->sim->dongles[hi].holder_id != -1)
		return (0);
	if (now < coder->sim->dongles[lo].next_available_time_ms)
		return (0);
	if (now < coder->sim->dongles[hi].next_available_time_ms)
		return (0);
	return (1);
}

int	take_dongles_and_log(t_coder *coder)
{
	int	lo;
	int	hi;

	lo = coder->left_dongle_index;
	hi = coder->right_dongle_index;
	if (lo > hi)
	{
		int tmp = lo; lo = hi; hi = tmp;
	}
	while (1)
	{
		if (is_stopped(coder))
			return (0);
		pthread_mutex_lock(&coder->sim->dongles[lo].mutex);
		pthread_mutex_lock(&coder->sim->dongles[hi].mutex);
		if (both_free(coder, lo, hi))
			break ;
		pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
		pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
		usleep(100);
	}
	coder->sim->dongles[coder->left_dongle_index].holder_id = coder->id;
	coder->sim->dongles[coder->right_dongle_index].holder_id = coder->id;
	pthread_mutex_unlock(&coder->sim->dongles[hi].mutex);
	pthread_mutex_unlock(&coder->sim->dongles[lo].mutex);
	pthread_mutex_lock(&coder->sim->stop_mutex);
	coder->is_working = 1;
	coder->last_compile_start_ms = get_time_now(coder);
	pthread_mutex_unlock(&coder->sim->stop_mutex);
	pthread_mutex_lock(&coder->sim->print_mutex);
	printf("%ld Coder %d has taken a dongle\n", get_time_now(coder), coder->id);
	printf("%ld Coder %d has taken a dongle\n", get_time_now(coder), coder->id);
	pthread_mutex_unlock(&coder->sim->print_mutex);
	return (1);
}
