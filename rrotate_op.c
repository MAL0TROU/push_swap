#include "push_swap.h"

void	rra(t_stack *stack)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
}

void	rrb(t_stack *stack)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
}

void	rrr(t_stack *stack_a, t_stack *stack_b)
{
	rra(stack_a);
	rrb(stack_b);
}
