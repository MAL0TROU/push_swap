SRC = ft_split.c ft_strlcpy.c gen_utils2.c medium.c push_op.c rotate_op.c stack_utils2.c swap_op.c bench.c ft_atoi.c ft_strchr.c ft_strlen.c gen_utils.c main.c	parser.c parser2.c rrotate_op.c stack_utils3.c complex.c ft_isdigit.c ft_strdup.c ft_strncmp.c simple.c stack_utils.c ft_dprintf.c conv_fd.c conv_fd2.c str.c ft_math.c

all:
	cc $(SRC) -o push_swap -g
bonus: checker.c checker
	cc checker.c  *_bonus.c *utils*.c get_next_line.c ft*.c parser*.c conv*.c str.c -o checker -g
clean:
	rm push_swap
