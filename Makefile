SRC = ft_split.c ft_strlcpy.c gen_utils*.c medium.c push_op.c rotate_op.c stack_utils*.c swap_op.c bench.c ft_atoi.c ft_strchr.c ft_strlen.c  main.c parser.c rrotate_op.c complex.c ft_isdigit.c ft_strdup.c ft_strcmp.c simple.c ft_dprintf.c conv*.c str.c ft_math.c parser_utils*.c ft_strncmp.c
BONUS_NAME = checker
BONUS_SRC = checker_bonus.c parser_bonus.c push_op_bonus.c swap_op_bonus.c rotate_op_bonus.c rrotate_op_bonus.c stack_utils.c get_next_line.c get_next_line_utils.c ft_split.c ft_strlcpy.c ft_strchr.c ft_strlen.c ft_strdup.c ft_strcmp.c ft_strncmp.c ft_math.c ft_isdigit.c ft_atoi.c gen_utils.c parser_utils.c parser_utils2.c conv_fd.c conv_fd2.c ft_dprintf.c str.c
BONUS_OBJ = $(BONUS_SRC:.c=.o)
CFLAGS = -Wall -Wextra -Werror

all:
	cc $(SRC) -o push_swap
bonus: $(BONUS_NAME)
$(BONUS_NAME): $(BONUS_OBJ)
	cc $(CFLAGS) $(BONUS_OBJ) -o $(BONUS_NAME)
%.o: %.c
	cc $(CFLAGS) -c $< -o $@
clean:
	rm -f push_swap $(BONUS_OBJ)
fclean: clean
	rm -f $(BONUS_NAME)
