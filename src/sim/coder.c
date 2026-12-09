/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:47:02 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/08 22:43:34 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	run_single_coder(t_coder *coder)
{
	pthread_mutex_lock(&coder->left_dongle->mutex);
	coder->left_dongle->is_taken = 1;
	pthread_mutex_unlock(&coder->left_dongle->mutex);
	print_log(coder->sim, coder->id, "has taken a dongle", 0);
	while (!is_sim_stopped(coder->sim))
		usleep(500);
	pthread_mutex_lock(&coder->left_dongle->mutex);
	coder->left_dongle->is_taken = 0;
	pthread_mutex_unlock(&coder->left_dongle->mutex);
}

static void	compile_phase(t_coder *coder)
{
	pthread_mutex_lock(&coder->state_mutex);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state_mutex);
	print_log(coder->sim, coder->id, "is compiling", 0);
	smart_usleep(coder->sim, coder->sim->cfg.time_to_compile);
	pthread_mutex_lock(&coder->state_mutex);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_mutex);
}

static void	release_dongles(t_coder *coder)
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

static void	debug_and_refactor(t_coder *coder)
{
	print_log(coder->sim, coder->id, "is debugging", 0);
	smart_usleep(coder->sim, coder->sim->cfg.time_to_debug);
	if (is_sim_stopped(coder->sim))
		return ;
	print_log(coder->sim, coder->id, "is refactoring", 0);
	smart_usleep(coder->sim, coder->sim->cfg.time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->sim->cfg.number_of_coders == 1)
	{
		run_single_coder(coder);
		return (NULL);
	}
	if (coder->id % 2 == 0)
		usleep(1000);
	while (!is_sim_stopped(coder->sim))
	{
		if (acquire_dongles(coder) != 0)
			break ;
		compile_phase(coder);
		release_dongles(coder);
		debug_and_refactor(coder);
	}
    return (NULL);
}
