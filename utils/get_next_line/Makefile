SRCS = get_next_line.c get_next_line_utils.c

OBJ = $(SRCS:%.c=%.o)
CFLAGS = -Wall -Wextra -Werror
CC = cc
NAME = get_next_line.a

all: $(NAME)

$(NAME): $(OBJ)
	ar -crs $@ $^

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all fclean clean re bonus
