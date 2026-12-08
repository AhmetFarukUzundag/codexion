/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 11:27:09 by auzundag          #+#    #+#             */
/*   Updated: 2026/11/30 11:27:31 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>
# include "heap.h"

typedef struct s_sim	t_sim;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				is_taken;
	long			cooldown_until;
	long			ticket_counter;
	t_heap			wait_queue;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	long			last_compile_start;
	int				compile_count;
	pthread_mutex_t	state_mutex;
	t_sim			*sim;
}	t_coder;

typedef struct s_sim
{
	t_config		cfg;
	long			start_time;
	int				stop_flag;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor_thread;
}	t_sim;

int		init_sim(t_sim *sim, t_config cfg);
void	cleanup_sim(t_sim *sim);
void	destroy_dongles(t_dongle *dongles, int count);
void	destroy_coders(t_coder *coders, int count);

long	get_time_ms(void);
int		is_sim_stopped(t_sim *sim);
void	set_sim_stopped(t_sim *sim, int value);
void	smart_usleep(t_sim *sim, long duration_ms);
void	print_log(t_sim *sim, int coder_id, const char *status,
			int is_burnout);

int		acquire_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);

void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
void	wake_all_dongles(t_sim *sim);

#endif
