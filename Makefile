CC=cc

NAME = push_swap

SRC = ops.c gen_utils.c medium.c push_op.c rotate_op.c stack_utils.c stack_utils2.c swap_op.c bench.c main.c parser.c rrotate_op.c complex.c simple.c ft_dprintf.c ft_convert.c ft_convert2.c ft_string.c ft_string2.c ft_string3.c ft_math.c parser_utils.c parser_utils2.c

OBJS = $(SRC:.c=_man.o)

BONUS_NAME = checker

BONUS_SRC = checker_bonus.c checker_utils.c parser_bonus.c ops.c push_op_bonus.c swap_op_bonus.c rotate_op_bonus.c rrotate_op_bonus.c stack_utils.c get_next_line.c get_next_line_utils.c gen_utils.c parser_utils.c parser_utils2.c ft_string.c ft_string2.c ft_string3.c

BONUS_OBJS = $(BONUS_SRC:.c=_bon.o)

CFLAGS = -Wall -Wextra -Werror

HEADERS = algos.h ops.h bench.h ft_convert.h defs.h ft_dprintf.h ft_math.h gen_utils.h parser.h push_swap.h stack_utils.h ft_string.h

HEADERS_BONUS = parser.h checker_bonus.h defs.h ops.h gen_utils.h get_next_line.h parser_bonus.h stack_utils.h ft_string.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $@

%_man.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

%_bon.o: %.c $(HEADERS_BONUS)
	$(CC) $(CFLAGS) -c $< -o $@

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

re: fclean all

.PHONY: clean
