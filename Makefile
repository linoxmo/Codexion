NAME = codexion

SRCS = main.c helper.c parsing.c thread_manager.c thread_init.c \
	thread_working.c dongle_attribution.c monitor.c \
	queu.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
LDFLAGS = -pthread

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

debug: fclean
	$(CC) -Wall -Wextra -g -pthread $(SRCS) -o codexion_dbg

tsan:
	$(CC) -Wall -Wextra -g -pthread -fsanitize=thread $(SRCS) -o codexion_tsan

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME) codexion_dbg codexion_tsan

re: fclean all

.PHONY: all clean fclean re debug tsan