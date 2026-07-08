CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
NAME = codexion
SRCS = main.c parse.c sim.c init.c thread.c burnout.c work.c dongle.c heap.c heap2.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
