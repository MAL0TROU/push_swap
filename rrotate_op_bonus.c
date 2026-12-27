/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrotate_op_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:10 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/17 14:26:52 by codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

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
