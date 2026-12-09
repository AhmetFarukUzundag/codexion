/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:29:30 by auzundag          #+#    #+#             */
/*   Updated: 2026/12/09 22:03:00 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	print_usage(void)
{
	fprintf(stderr, "Error: invalid number of arguments\n");
	fprintf(stderr, "Usage: ./codexion <coders> <burnout> <compile>");
	fprintf(stderr, " <debug> <refactor> <compiles> <cooldown> <sched>\n");
}

static void	init_timestamps(t_sim *sim)
{
	int	i;

	sim->start_time = get_time_ms();
	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
}

static int	join_coders(t_sim *sim, int count, int abort_sim)
{
	int	i;

	if (abort_sim)
	{
		set_sim_stopped(sim, 1);
		wake_all_dongles(sim);
	}
	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
	if (abort_sim)
		return (-1);
	return (0);
}

static int	run_simulation(t_sim *sim)
{
	pthread_t	monitor;
	int			i;

	init_timestamps(sim);
	i = 0;
	while (i < sim->cfg.number_of_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (join_coders(sim, i, 1));
		i++;
	}
	if (pthread_create(&monitor, NULL, monitor_routine, sim) != 0)
		return (join_coders(sim, i, 1));
	pthread_join(monitor, NULL);
	return (join_coders(sim, sim->cfg.number_of_coders, 0));
}

int	main(int argc, char *argv[])
{
	t_config	config;
	t_sim		sim;
	int			ret;

	if (argc != REQUIRED_ARGS || !argv)
	{
		print_usage();
		return (1);
	}
	memset(&config, 0, sizeof(config));
	if (parse_args(argv, &config) != 0)
	{
		fprintf(stderr, "Error: invalid arguments\n");
		return (1);
	}
	if (init_sim(&sim, config) != 0)
	{
		fprintf(stderr, "Error: simulation initialization failed\n");
		return (1);
	}
	ret = run_simulation(&sim);
	cleanup_sim(&sim);
	return (ret != 0);
}
