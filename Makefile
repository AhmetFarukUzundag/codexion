NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
INCLUDES	= -Isrc/includes
RM			= rm -f

OBJ_DIR		= obj
HEADERS		= src/includes/codexion.h

SRCS		= codexion.c \
			  src/args.c \
			  src/heap/min_heap.c \
			  src/heap/heap_utils.c \
			  src/sim/init.c \
			  src/sim/cleanup.c \
			  src/sim/utils.c \
			  src/sim/dongle.c \
			  src/sim/coder.c \
			  src/sim/monitor.c

OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: %.c $(HEADERS)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re