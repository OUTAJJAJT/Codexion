#include "codexion.h"

static void	init_coders(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].compile_count = 0;
		sim->coders[i].last_compile_start_ms = 0;
		sim->coders[i].is_working = 0;
		sim->coders[i].config = &sim->config;
		sim->coders[i].left_dongle_index = i;
		sim->coders[i].right_dongle_index = (i + 1) % sim->config.number_of_coders;
		sim->coders[i].sim = sim;
		i++;
	}
}

static void	init_dongles(t_simulation *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.number_of_coders)
	{
		sim->dongles[i].id = i + 1;
		sim->dongles[i].holder_id = -1;
		sim->dongles[i].next_available_time_ms = 0;
		sim->dongles[i].heap_cap = sim->config.number_of_coders;
		sim->dongles[i].heap_size = 0;
		sim->dongles[i].next_seq = 0;
		sim->dongles[i].heap = malloc(sizeof(t_waitnode) * sim->config.number_of_coders);
		pthread_mutex_init(&sim->dongles[i].mutex, NULL);
		i++;
	}
}

static void	cleanup_sim(t_simulation *sim)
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
		pthread_create(&sim->coder_threads[i], NULL, coder_routine, &sim->coders[i]);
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

static void	init_simulation(t_simulation *sim)
{
	struct timeval	tv;
	int				n;

	n = sim->config.number_of_coders;
	sim->coders = malloc(sizeof(t_coder) * n);
	sim->dongles = malloc(sizeof(t_dongle) * n);
	sim->coder_threads = malloc(sizeof(pthread_t) * n);
	if (!sim->coders || !sim->dongles || !sim->coder_threads)
		ft_error();
	sim->stop = 0;
	pthread_mutex_init(&sim->stop_mutex, NULL);
	pthread_mutex_init(&sim->print_mutex, NULL);
	init_coders(sim);
	init_dongles(sim);
	gettimeofday(&tv, NULL);
	sim->start_time_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}

void	start_simulation(t_simulation *sim)
{
	init_simulation(sim);
	if (sim->config.number_of_coders == 1)
		return (single_coder(sim));
	run_threads(sim);
	cleanup_sim(sim);
}

void	single_coder(t_simulation *sim)
{
	t_coder	*coder;
	long	now;

	coder = &sim->coders[0];
	coder->last_compile_start_ms = 0;
	usleep(coder->config->time_to_burnout * 1000);
	now = get_time_now(coder);
	pthread_mutex_lock(&sim->print_mutex);
	printf("%ld Coder %d burned out\n", now, coder->id);
	pthread_mutex_unlock(&sim->print_mutex);
	cleanup_sim(sim);
}
