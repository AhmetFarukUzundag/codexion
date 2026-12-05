/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 23:14:29 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/05 15:45:00 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
}

int	is_sim_stopped(t_sim *sim)
{
	int	stopped;

	pthread_mutex_lock(&sim->stop_mutex);
	stopped = sim->stop_flag;
	pthread_mutex_unlock(&sim->stop_mutex);
	return (stopped);
}

void	set_sim_stopped(t_sim *sim, int value)
{
	pthread_mutex_lock(&sim->stop_mutex);
	sim->stop_flag = value;
	pthread_mutex_unlock(&sim->stop_mutex);
}

void	smart_usleep(t_sim *sim, long duration_ms)
{
	long	start;

	start = get_time_ms();
	while (!is_sim_stopped(sim) && (get_time_ms() - start) < duration_ms)
		usleep(500);
}

void	print_log(t_sim *sim, int coder_id, const char *status,
			int is_burnout)
{
	long	timestamp;

	pthread_mutex_lock(&sim->log_mutex);
	if (!is_sim_stopped(sim))
	{
		if (is_burnout)
			set_sim_stopped(sim, 1);
		timestamp = get_time_ms() - sim->start_time;
		printf("%ld %d %s\n", timestamp, coder_id, status);
	}
	pthread_mutex_unlock(&sim->log_mutex);
}
