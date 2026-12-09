/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 20:54:00 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/09 21:12:51 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	enqueue_request(t_coder *coder, t_dongle *dongle)
{
	t_heap_node	node;

	node.coder_id = coder->id;
	node.arrival_order = dongle->ticket_counter++;
	pthread_mutex_lock(&coder->state_mutex);
	node.deadline = coder->last_compile_start
		+ coder->sim->cfg.time_to_burnout;
	pthread_mutex_unlock(&coder->state_mutex);
	heap_push(&dongle->wait_queue, node);
}

static int	is_dongle_ready(t_coder *coder, t_dongle *dongle, int *need_timed)
{
	t_heap_node	top;

	*need_timed = 0;
	if (dongle->is_taken)
		return (0);
	if (heap_peek(&dongle->wait_queue, &top) != 0
		|| top.coder_id != coder->id)
		return (0);
	if (get_time_ms() < dongle->cooldown_until)
	{
		*need_timed = 1;
		return (0);
	}
	return (1);
}

static int	take_one_dongle(t_coder *coder, t_dongle *dongle)
{
	t_heap_node		top;
	struct timespec	ts;
	int				timed;

	pthread_mutex_lock(&dongle->mutex);
	enqueue_request(coder, dongle);
	while (!is_sim_stopped(coder->sim)
		&& !is_dongle_ready(coder, dongle, &timed))
	{
		if (timed)
		{
			ts.tv_sec = dongle->cooldown_until / 1000L;
			ts.tv_nsec = (dongle->cooldown_until % 1000L) * 1000000L;
			pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &ts);
		}
		else
			pthread_cond_wait(&dongle->cond, &dongle->mutex);
	}
	if (!is_sim_stopped(coder->sim) && heap_pop(&dongle->wait_queue, &top) == 0)
		dongle->is_taken = 1;
	pthread_mutex_unlock(&dongle->mutex);
	if (is_sim_stopped(coder->sim))
		return (-1);
	print_log(coder->sim, coder->id, "has taken a dongle", 0);
	return (0);
}

int	acquire_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left_dongle;
	second = coder->right_dongle;
	if (first->id > second->id)
	{
		first = coder->right_dongle;
		second = coder->left_dongle;
	}
	if (take_one_dongle(coder, first) != 0)
		return (-1);
	if (take_one_dongle(coder, second) != 0)
	{
		pthread_mutex_lock(&first->mutex);
		first->is_taken = 0;
		pthread_cond_broadcast(&first->cond);
		pthread_mutex_unlock(&first->mutex);
		return (-1);
	}
	return (0);
}

void	release_dongles(t_coder *coder)
{
	long	until;

	until = get_time_ms() + coder->sim->cfg.dongle_cooldown;
	pthread_mutex_lock(&coder->left_dongle->mutex);
	coder->left_dongle->is_taken = 0;
	coder->left_dongle->cooldown_until = until;
	pthread_cond_broadcast(&coder->left_dongle->cond);
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	pthread_mutex_lock(&coder->right_dongle->mutex);
	coder->right_dongle->is_taken = 0;
	coder->right_dongle->cooldown_until = until;
	pthread_cond_broadcast(&coder->right_dongle->cond);
	pthread_mutex_unlock(&coder->right_dongle->mutex);
}
