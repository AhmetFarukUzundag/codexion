/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: auzundag <auzundag@student.42istanbul.com.tr  + +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 11:29:56 by auzundag          #+#    #+#             */
/*   Updated: 2026/11/28 11:29:56 by auzundag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "args.h"

static int	parse_positive_int(const char *str, int *out)
{
	int	res;
	int	digit;
	int	i;

	if (!str || str[0] == '\0')
		return (-1);
	i = 0;
	if (str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (-1);
	res = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		digit = str[i] - '0';
		if (res > (INT_MAX - digit) / 10)
			return (-1);
		res = (res * 10) + digit;
		i++;
	}
	*out = res;
	return (0);
}

static void	assign_numbers(int vals[7], t_config *cfg)
{
	cfg->number_of_coders = vals[0];
	cfg->time_to_burnout = vals[1];
	cfg->time_to_compile = vals[2];
	cfg->time_to_debug = vals[3];
	cfg->time_to_refactor = vals[4];
	cfg->number_of_compiles_required = vals[5];
	cfg->dongle_cooldown = vals[6];
}

static int	parse_scheduler(const char *arg, t_scheduler *out)
{
	if (strcmp(arg, "fifo") == 0)
		*out = SCHEDULER_FIFO;
	else if (strcmp(arg, "edf") == 0)
		*out = SCHEDULER_EDF;
	else
		return (-1);
	return (0);
}

int	parse_args(char *argv[], t_config *cfg)
{
	int	vals[7];
	int	i;

	i = 0;
	while (i < 7)
	{
		if (parse_positive_int(argv[i + 1], &vals[i]) != 0)
			return (-1);
		i++;
	}
	if (vals[0] < 1)
		return (-1);
	assign_numbers(vals, cfg);
	if (parse_scheduler(argv[8], &cfg->scheduler) != 0)
		return (-1);
	return (0);
}
