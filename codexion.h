/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hiouzddo <hiouzddo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/08 11:41:27 by hiouzddo          #+#    #+#             */
/*   Updated: 2026/07/09 16:46:46 by hiouzddo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>
# include <limits.h>

typedef struct s_simulation	t_simulation;

typedef struct s_waitnode
{
	int		coder_id;
	long	priority;
	long	seq;
}	t_waitnode;

typedef struct s_config
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char	*scheduler;
}	t_config;

typedef struct s_coder
{
	int				id;
	int				compile_count;
	int				is_working;
	long			last_compile_start_ms;
	long			last_cycle_end_ms;
	t_config		*config;
	int				left_dongle_index;
	int				right_dongle_index;
	t_simulation	*sim;
}	t_coder;

typedef struct s_dongle
{
	int				id;
	int				holder_id;
	long			next_available_time_ms;
	t_waitnode		*heap;
	int				heap_size;
	int				heap_cap;
	long			next_seq;
	pthread_mutex_t	mutex;
}	t_dongle;

typedef struct s_simulation
{
	t_config		config;
	long			start_time_ms;
	t_coder			*coders;
	t_dongle		*dongles;
	pthread_t		*coder_threads;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_t		monitor_thread;
}	t_simulation;

void		parse_args(int argc, char **argv, t_config *arguments);
void		ft_error(void);
char		*ft_strdup(const char *source);
void		start_simulation(t_simulation *sim);
void		init_simulation(t_simulation *sim);
void		single_coder(t_simulation *sim);
void		cleanup_sim(t_simulation *sim);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
long		get_time_now(t_coder *coder);
int			is_stopped(t_coder *coder);
void		check_burnout(t_simulation *sim);
void		perform_work_cycle(t_coder *coder);
void		release_dongles(t_coder *coder);
int			wait_for_dongles(t_coder *coder, int lo, int hi);
int			take_dongles_and_log(t_coder *coder);
int			heap_push(t_dongle *d, int coder_id, long priority);
t_waitnode	*heap_peek_min(t_dongle *d);
int			heap_pop_min(t_dongle *d);
int			heap_remove(t_dongle *d, int coder_id);
void		heap_sift_up(t_dongle *d, int idx);
void		heap_sift_down(t_dongle *d, int idx);

#endif
