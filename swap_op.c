/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:35 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 17:07:26 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sa(t_stack *stack, t_ops *ops)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
	write(1, "sa\n", 3);
	ops->sa++;
	ops->total++;
}

void	sb(t_stack *stack, t_ops *ops)
{
	int	tmp_val;

	if (stack->size < 2)
		return ;
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
	write(1, "sb\n", 3);
	ops->sb++;
	ops->total++;
}

void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	sa(stack_a, ops);
	sb(stack_b, ops);
}
