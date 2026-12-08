#include "../push_swap.h"

void	ft_lstclear(t_stack *stack)
{
	t_node	*current;

	if (!stack->top)
		return ;
	while (stack->top)
	{
		current = stack->top;
		ft_lst_rmv(stack, current);
		free(current);
	}
}

void	ft_stack_init(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	stack_a->top = NULL;
	stack_a->size = 0;
	stack_b->top = NULL;
	stack_b->size = 0;
	*ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0};
}
