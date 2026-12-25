#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>
# include <stdio.h>

typedef struct s_node
{
	int				val;
	int				rank;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	size_t	size;
}	t_stack;

typedef struct s_ops
{
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
	size_t	total;
}	t_ops;

typedef enum e_algo
{
	SIMPLE_ALGO,
	MEDIUM_ALGO,
	COMPLEX_ALGO
}	t_algo;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	INVALID_STG
}	t_strategy;

typedef struct s_args
{
	int		*numbers;
	size_t	count;
	t_strategy strategy;
	int		strategy_set;
	int		bench;
}	t_args;

void	ft_init(t_args *args);
int		ft_parse_args(int argc, char **argv, t_args *args);

void	sa(t_stack *stack, t_ops *ops);
void	sb(t_stack *stack, t_ops *ops);
void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	pa(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	pb(t_stack *stack_b, t_stack *stack_a, t_ops *ops);
void	ra(t_stack *stack, t_ops *ops);
void	rb(t_stack *stack, t_ops *ops);
void	rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	rra(t_stack *stack, t_ops *ops);
void	rrb(t_stack *stack, t_ops *ops);
void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops);

#endif
