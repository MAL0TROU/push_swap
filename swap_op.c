#include "push_swap.h"

void	sa(t_stack *stack)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
}

void	sb(t_stack *stack)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
}

void	ss(t_stack *stack_a, t_stack *stack_b)
{
	sa(stack_a);
	sb(stack_b);
}
