/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrotate_op.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:10 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 17:07:38 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rra(t_stack *stack, t_ops *ops)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
	write(1, "rra\n", 4);
	ops->rra++;
	ops->total++;
}

void	rrb(t_stack *stack, t_ops *ops)
{
	if (!stack || !stack->top)
		return ;
	stack->top = stack->top->prev;
	write(1, "rrb\n", 4);
	ops->rrb++;
	ops->total++;
}

void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	rra(stack_a, ops);
	rrb(stack_b, ops);
}
