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
	t_node	*tmp;

	if (stack_b->size == 0)
		return ;
	tmp = stack_b->top;
	ft_lst_rmv(stack_b, stack_b->top);
	ft_lstadd_front(stack_a, tmp);
	write(1, "pa\n", 3);
	ops->pa++;
	ops->total++;
}

void	pb(t_stack *stack_b, t_stack *stack_a, t_ops *ops)
{
	t_node	*tmp;

	if (stack_a->size == 0)
		return ;
	tmp = stack_a->top;
	ft_lst_rmv(stack_a, stack_a->top);
	ft_lstadd_front(stack_b, tmp);
	write(1, "pb\n", 3);
	ops->pb++;
	ops->total++;
}
