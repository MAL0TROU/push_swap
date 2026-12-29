/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:46:49 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 17:07:10 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	if (!push(stack_a, stack_b, ops))
		return ;
	if (ops)
		ops->pa++;
	write(1, "pa\n", 3);
}

void	pb(t_stack *stack_b, t_stack *stack_a, t_ops *ops)
{
	if (!push(stack_b, stack_a, ops))
		return ;
	if (ops)
		ops->pb++;
	write(1, "pb\n", 3);
}
