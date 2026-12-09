/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:19:21 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/08 22:01:40 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wake_all_dongles(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		pthread_mutex_lock(&sim->dongles[i].mutex);
		pthread_cond_broadcast(&sim->dongles[i].cond);
		pthread_mutex_unlock(&sim->dongles[i].mutex);
		i++;
	}
}

static int	check_coder_burnout(t_sim *sim, int i)
{
	long	last_compile;

	pthread_mutex_lock(&sim->coders[i].state_mutex);
	last_compile = sim->coders[i].last_compile_start;
	pthread_mutex_unlock(&sim->coders[i].state_mutex);
	if ((get_time_ms() - last_compile) >= sim->cfg.time_to_burnout)
	{
		print_log(sim, sim->coders[i].id, "burned out", 1);
		return (1);
	}
	return (0);
}

static int	check_all_compiled(t_sim *sim)
{
	int	i;
	int	done;

	i = 0;
	done = 0;
	while (i < sim->cfg.number_of_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_mutex);
		if (sim->coders[i].compile_count
			>= sim->cfg.number_of_compiles_required)
			done++;
		pthread_mutex_unlock(&sim->coders[i].state_mutex);
		i++;
	}
	return (done == sim->cfg.number_of_coders);
}

static int	scan_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		if (check_coder_burnout(sim, i))
			return (1);
		i++;
	}
	if (check_all_compiled(sim))
	{
		pthread_mutex_lock(&sim->log_mutex);
		set_sim_stopped(sim, 1);
		pthread_mutex_unlock(&sim->log_mutex);
		return (1);
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!is_sim_stopped(sim))
	{
		if (scan_coders(sim))
			break ;
		usleep(1000);
	}
	wake_all_dongles(sim);
	return (NULL);
}
