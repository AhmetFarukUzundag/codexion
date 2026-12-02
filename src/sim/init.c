/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/2 21:23:09 by auzundag          #+#    #+#              */
/*   Updated: 2026/12/2 22:38:33 by auzundag         ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_one_dongle(t_dongle *dongle, int id, t_scheduler sched)
{
	dongle->id = id;
	dongle->is_taken = 0;
	dongle->cooldown_until = 0;
	dongle->ticket_counter = 0;
	if (pthread_mutex_init(&dongle->mutex, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->mutex);
		return (-1);
	}
	if (heap_init(&dongle->wait_queue, 2, sched) != 0)
	{
		pthread_cond_destroy(&dongle->cond);
		pthread_mutex_destroy(&dongle->mutex);
		return (-1);
	}
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->cfg.number_of_coders;
	sim->dongles = malloc(sizeof(t_dongle) * n);
	if (!sim->dongles)
		return (-1);
	i = 0;
	while (i < n)
	{
		if (init_one_dongle(&sim->dongles[i], i, sim->cfg.scheduler) != 0)
		{
			destroy_dongles(sim->dongles, i);
			sim->dongles = NULL;
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;
	int	n;

	n = sim->cfg.number_of_coders;
	sim->coders = malloc(sizeof(t_coder) * n);
	if (!sim->coders)
		return (-1);
	memset(sim->coders, 0, sizeof(t_coder) * n);
	i = 0;
	while (i < n)
	{
		sim->coders[i].id = i + 1;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % n];
		sim->coders[i].sim = sim;
		if (pthread_mutex_init(&sim->coders[i].state_mutex, NULL) != 0)
		{
			destroy_coders(sim->coders, i);
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	init_global_mutexes(t_sim *sim)
{
	if (pthread_mutex_init(&sim->stop_mutex, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&sim->log_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mutex);
		return (-1);
	}
	return (0);
}

int	init_sim(t_sim *sim, t_config cfg)
{
	if (!sim)
		return (-1);
	memset(sim, 0, sizeof(t_sim));
	sim->cfg = cfg;
	if (init_global_mutexes(sim) != 0)
		return (-1);
	if (init_dongles(sim) != 0)
	{
		pthread_mutex_destroy(&sim->stop_mutex);
		pthread_mutex_destroy(&sim->log_mutex);
		return (-1);
	}
	if (init_coders(sim) != 0)
	{
		destroy_dongles(sim->dongles, sim->cfg.number_of_coders);
		pthread_mutex_destroy(&sim->stop_mutex);
		pthread_mutex_destroy(&sim->log_mutex);
		return (-1);
	}
	return (0);
}
