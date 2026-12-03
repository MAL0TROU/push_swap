#include "push_swap.h"

void	rra(t_stack *stack, t_ops *ops)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
	//write(1, "rra\n", 4);
	ops->rra++;
}

void	rrb(t_stack *stack, t_ops *ops)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
	//write(1, "rrb\n", 4);
	ops->rrb++;
}

void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	rra(stack_a, ops);
	rrb(stack_b, ops);
}
