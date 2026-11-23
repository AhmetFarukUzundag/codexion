#ifndef ARGS_H
# define ARGS_H

typedef enum e_scheduler
{
	SCHEDULER_FIFO,
	SCHEDULER_EDF
}	t_scheduler;

#define REQUIRED_ARGS 9

#include <string.h>
#include <limits.h>
#include <stdio.h>

typedef struct s_config
{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	t_scheduler	scheduler;
}	t_config;

int	parse_args(char *argv[], t_config *cfg);

#endif
