#include "args.h"

int main(int argc, char *argv[])
{
    if (argc != REQUIRED_ARGS)
    {
        printf("error");
        return (1);
    }
    t_config config;
    memset(&config, 0, sizeof(config));
    if (parse_args(argv, &config) != 0)
        printf("error\n");
}
