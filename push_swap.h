#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>
# include <stdio.h>

# define MAX(a, b) (a > b) ? a : b
# define MIN(a, b) (a < b) ? a : b

# define SPACE ' '
# define BENCH_ARG "--bench"
# define SIMP_ARG "--simple"
# define MEDI_ARG "--medium"
# define COMP_ARG "--complex"
# define ADAP_ARG "--adaptive"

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
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
}	t_ops;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	INVALID_STG
}	t_strategy;

t_node	*ft_new_node(int val);
void	ft_lstadd_front(t_stack *stack, t_node *new);
void	ft_lstadd_back(t_stack *stack, t_node *new);
void	ft_lst_rmv(t_stack *stack, t_node *node);
void	ft_lstclear(t_stack *stack);
void	list_printf(t_stack *stack, char *name);
void	list_print_ranks(t_stack *stack, char *name);
void	sa(t_stack *stack, t_ops *ops);
void	sb(t_stack *stack, t_ops *ops);
void	pa(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	pb(t_stack *stack_b, t_stack *stack_a, t_ops *ops);
void	ra(t_stack *stack, t_ops *ops);
void	rb(t_stack *stack, t_ops *ops);
void	rra(t_stack *stack, t_ops *ops);
void	rrb(t_stack *stack, t_ops *ops);
void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
#endif
