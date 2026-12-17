/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_op.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:03 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 17:07:57 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_stack *stack, t_ops *ops)
{
	if (stack->size < 2)
		return ;
	stack->top = stack->top->next;
	write(1, "ra\n", 3);
	ops->ra++;
	ops->total++;
}

void	rb(t_stack *stack, t_ops *ops)
{
	if (stack->size < 2)
		return ;
	stack->top = stack->top->next;
	write(1, "rb\n", 3);
	ops->rb++;
	ops->total++;
}

void	rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	ra(stack_a, ops);
	rb(stack_b, ops);
}
