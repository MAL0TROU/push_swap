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
