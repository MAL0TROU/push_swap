SRC = ft_split.c ft_strlcpy.c gen_utils*.c medium.c push_op.c rotate_op.c stack_utils*.c swap_op.c bench.c ft_atoi.c ft_strchr.c ft_strlen.c  main.c parser.c rrotate_op.c complex.c ft_isdigit.c ft_strdup.c ft_strcmp.c simple.c ft_dprintf.c conv*.c str.c ft_math.c parser_utils*.c ft_strncmp.c

all:
	cc $(SRC) -o push_swap -g
checker: checker.c
	cc checker.c  swap_op.c rotate_op.c rrotate_op.c push_op.c stack_utils*.c ft_strncmp.c ft_split.c ft_strlen.c ft_strdup.c get_next_line.c get_next_line_utils.c ft_atoi.c ft_isdigit.c ft_strlcpy.c gen_utils.c ft_strchr.c parser.c -o checker -g
clean:
	rm push_swap
