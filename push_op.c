#include "push_swap.h"

void	pa(t_stack *stack_a, t_stack *stack_b)
{
	t_node	*tmp;

	if (stack_b->size == 0)
		return ;
	tmp = stack_b->top;
	ft_lst_rmv(stack_b, stack_b->top);
	ft_lstadd_front(stack_a, tmp);
}

void	pb(t_stack *stack_b, t_stack *stack_a)
{
	t_node	*tmp;

	if (stack_a->size == 0)
		return ;
	tmp = stack_a->top;
	ft_lst_rmv(stack_a, stack_a->top);
	ft_lstadd_front(stack_b, tmp);
}
