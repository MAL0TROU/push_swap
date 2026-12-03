#include "push_swap.h"

void	ra(t_stack *stack, t_ops *ops)
{
	if (stack->size < 2)
		return ;
	stack->top = stack->top->next;
	//write(1, "ra\n", 3);
	ops->ra++;
}

void	rb(t_stack *stack, t_ops *ops)
{
	if (stack->size < 2)
		return ;
	stack->top = stack->top->next;
	//write(1, "rb\n", 3);
	ops->rb++;
}

void	rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	ra(stack_a, ops);
	rb(stack_b, ops);
}
