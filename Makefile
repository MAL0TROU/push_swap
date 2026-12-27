NAME = push_swap

SRC = ft_split.c ft_strlcpy.c gen_utils.c medium.c push_op.c rotate_op.c stack_utils.c stack_utils2.c swap_op.c bench.c ft_atoi.c ft_strchr.c ft_strlen.c  main.c parser.c rrotate_op.c complex.c ft_isdigit.c ft_strdup.c ft_strcmp.c simple.c ft_dprintf.c conv_fd.c conv_fd2.c str.c ft_math.c parser_utils.c parser_utils2.c

OBJS = $(SRC:.c=.o)

BONUS_NAME = checker

BONUS_SRC = checker_bonus.c parser_bonus.c push_op_bonus.c swap_op_bonus.c rotate_op_bonus.c rrotate_op_bonus.c stack_utils.c stack_utils2.c get_next_line.c get_next_line_utils.c ft_split.c ft_strlcpy.c ft_strchr.c ft_strlen.c ft_strdup.c ft_strcmp.c ft_math.c ft_isdigit.c ft_atoi.c gen_utils.c parser_utils.c parser_utils2.c conv_fd.c conv_fd2.c ft_dprintf.c str.c

BONUS_OBJS = $(BONUS_SRC:.c=.o)

CFLAGS = -Wall -Wextra -Werror

HEADERS = algos.h bench.h conv.h defs.h ft_dprintf.h ft_math.h gen_utils.h libft.h parser.h push_swap.h stack_utils.h str.h

HEADERS_BONUS = checker_bonus.h defs.h gen_utils.h get_next_line.h libft.h parser_bonus.h push_swap.h stack_utils.h

all: $(NAME)

$(NAME): $(OBJS) $(HEADERS)
	cc $(OBJS) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS) $(HEADERS_BONUS)
	cc $(CFLAGS) $(BONUS_OBJS) -o $@

%.o: %.c
	cc $(CFLAGS) -c $< -o $@

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

.PHONY: clean
