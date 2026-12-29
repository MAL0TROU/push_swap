/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 00:00:00 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/29 01:30:00 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ops.h"

int	swap(t_stack *stack, t_ops *ops)
{
	int		tmp_val;
	size_t	tmp_rank;

	if (!stack || stack->size < 2)
		return (0);
	tmp_val = stack->top->val;
	stack->top->val = stack->top->next->val;
	stack->top->next->val = tmp_val;
	tmp_rank = stack->top->rank;
	stack->top->rank = stack->top->next->rank;
	stack->top->next->rank = tmp_rank;
	if (ops)
		ops->total++;
	return (1);
}

int	rrotate(t_stack *stack, t_ops *ops)
{
	if (!stack || stack->size < 2)
		return (0);
	stack->top = stack->top->prev;
	if (ops)
		ops->total++;
	return (1);
}

int	rotate(t_stack *stack, t_ops *ops)
{
	if (!stack || stack->size < 2)
		return (0);
	stack->top = stack->top->next;
	if (ops)
		ops->total++;
	return (1);
}

int	push(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	t_node	*tmp;

	if (!stack_a || !stack_b || stack_b->size == 0)
		return (0);
	tmp = stack_b->top;
	ft_lst_rmv(stack_b, stack_b->top);
	ft_lstadd_front(stack_a, tmp);
	if (ops)
		ops->total++;
	return (1);
}
