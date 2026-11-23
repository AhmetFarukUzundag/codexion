#include "args.h"

static int  parse_positive_int(const char *str, int *out)
{
    int		digit;
	int		i;   
    int	    res;

    i = 0;
    if (!str || str[i] == '\0')
        return (-1);
    if (str[i] == '+')
        i++;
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

int	parse_args(char *argv[], t_config *cfg)
{
	int	val;
	int	i;
	int	*ptr;

    ptr = &cfg->number_of_coders;

    i = 1;
    while (i < 8)
    {
        if (parse_positive_int(argv[i], &val) != 0)
            return (-1);
        *ptr = val;
        ptr++;
        i++;
    }

    if (strcmp(argv[8], "fifo") == 0)
        cfg->scheduler = SCHEDULER_FIFO;
    else if (strcmp(argv[8], "edf") == 0)
        cfg->scheduler = SCHEDULER_EDF;
    else
        return (-1);

	return (0);
}
