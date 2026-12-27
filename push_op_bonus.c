/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:46:49 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/17 14:26:52 by codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	pa(t_stack *stack_a, t_stack *stack_b)
{
	t_node	*tmp;

	if (stack_b->size == 0)
		return ;
	tmp = stack_b->top;
	ft_lst_rmv(stack_b, stack_b->top);
	ft_lstadd_front(stack_a, tmp);
}

void	pb(t_stack *stack_b, t_stack *stack_a)
{
	t_node	*tmp;

	if (stack_a->size == 0)
		return ;
	tmp = stack_a->top;
	ft_lst_rmv(stack_a, stack_a->top);
	ft_lstadd_front(stack_b, tmp);
}
