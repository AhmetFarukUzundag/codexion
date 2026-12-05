/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:27:09 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/02 17:30:33 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	destroy_dongles(t_dongle *dongles, int count)
{
	int	i;

	if (!dongles)
		return ;
	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&dongles[i].mutex);
		pthread_cond_destroy(&dongles[i].cond);
		heap_destroy(&dongles[i].wait_queue);
		i++;
	}
	free(dongles);
}

void	destroy_coders(t_coder *coders, int count)
{
	int	i;

	if (!coders)
		return ;
	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&coders[i].state_mutex);
		i++;
	}
	free(coders);
}

void	cleanup_sim(t_sim *sim)
{
	int	count;

	if (!sim)
		return ;
	count = sim->cfg.number_of_coders;
	destroy_coders(sim->coders, count);
	sim->coders = NULL;
	destroy_dongles(sim->dongles, count);
	sim->dongles = NULL;
	pthread_mutex_destroy(&sim->stop_mutex);
	pthread_mutex_destroy(&sim->log_mutex);
}
