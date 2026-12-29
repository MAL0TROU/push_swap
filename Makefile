NAME = push_swap

SRC = ops.c gen_utils.c medium.c push_op.c rotate_op.c stack_utils.c stack_utils2.c swap_op.c bench.c main.c parser.c rrotate_op.c complex.c simple.c ft_dprintf.c ft_convert.c ft_convert2.c ft_string.c ft_string2.c ft_string3.c ft_math.c parser_utils.c parser_utils2.c

OBJS = ops_man.o gen_utils_man.o medium_man.o push_op_man.o rotate_op_man.o stack_utils_man.o stack_utils2_man.o swap_op_man.o bench_man.o main_man.o parser_man.o rrotate_op_man.o complex_man.o simple_man.o ft_dprintf_man.o ft_convert_man.o ft_convert2_man.o ft_string_man.o ft_string2_man.o ft_string3_man.o ft_math_man.o parser_utils_man.o parser_utils2_man.o

BONUS_NAME = checker

BONUS_SRC = checker_bonus.c checker_utils.c parser_bonus.c ops.c push_op_bonus.c swap_op_bonus.c rotate_op_bonus.c rrotate_op_bonus.c stack_utils.c get_next_line.c get_next_line_utils.c gen_utils.c parser_utils.c parser_utils2.c ft_string.c ft_string2.c ft_string3.c

BONUS_OBJS = checker_bonus_bon.o checker_utils_bon.o parser_bonus_bon.o ops_bon.o push_op_bonus_bon.o swap_op_bonus_bon.o rotate_op_bonus_bon.o rrotate_op_bonus_bon.o stack_utils_bon.o get_next_line_bon.o get_next_line_utils_bon.o gen_utils_bon.o parser_utils_bon.o parser_utils2_bon.o ft_string_bon.o ft_string2_bon.o ft_string3_bon.o

CFLAGS = -Wall -Wextra -Werror

HEADERS = algos.h ops.h bench.h ft_convert.h defs.h ft_dprintf.h ft_math.h gen_utils.h parser.h push_swap.h stack_utils.h ft_string.h

HEADERS_BONUS = parser.h checker_bonus.h defs.h ops.h gen_utils.h get_next_line.h parser_bonus.h stack_utils.h ft_string.h

all: $(NAME)

$(NAME): $(OBJS)
	cc $(CFLAGS) $(OBJS) -o $@

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	cc $(CFLAGS) $(BONUS_OBJS) -o $@

%_man.o: %.c $(HEADERS)
	cc $(CFLAGS) -c $< -o $@

%_bon.o: %.c $(HEADERS_BONUS)
	cc $(CFLAGS) -c $< -o $@

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

re: fclean all

.PHONY: clean
