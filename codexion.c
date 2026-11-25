#include <stdio.h>
#include "args.h"

static void	print_usage(void)
{
	fprintf(stderr, "Error: invalid number of arguments\n");
	fprintf(stderr, "Usage: ./codexion <coders> <burnout> <compile>");
	fprintf(stderr, " <debug> <refactor> <compiles> <cooldown> <sched>\n");
}

int	main(int argc, char *argv[])
{
	t_config	config;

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
	return (0);
}
