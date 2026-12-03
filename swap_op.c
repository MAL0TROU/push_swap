#include "push_swap.h"

void	sa(t_stack *stack, t_ops *ops)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
	//write(1, "sa\n", 3);
	ops->sa++;
}

void	sb(t_stack *stack, t_ops *ops)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
	//write(1, "sb\n", 3);
	ops->sb++;
}

void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	sa(stack_a, ops);
	sb(stack_b, ops);
}
