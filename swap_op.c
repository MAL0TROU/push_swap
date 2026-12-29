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
	if (!swap(stack, ops))
		return ;
	if (ops)
		ops->sa++;
	write(1, "sa\n", 3);
}

void	sb(t_stack *stack, t_ops *ops)
{
	if (!swap(stack, ops))
		return ;
	if (ops)
		ops->sb++;
	write(1, "sb\n", 3);
}

void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	int	did_a;
	int	did_b;

	did_a = swap(stack_a, NULL);
	did_b = swap(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
	if (ops)
	{
		ops->ss++;
		ops->total++;
	}
	write(1, "ss\n", 3);
}
