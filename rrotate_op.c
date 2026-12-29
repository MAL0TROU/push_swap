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
	if (!rrotate(stack, ops))
		return ;
	if (ops)
		ops->rra++;
	write(1, "rra\n", 4);
}

void	rrb(t_stack *stack, t_ops *ops)
{
	if (!rrotate(stack, ops))
		return ;
	if (ops)
		ops->rrb++;
	write(1, "rrb\n", 4);
}

void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	int	did_a;
	int	did_b;

	did_a = rrotate(stack_a, NULL);
	did_b = rrotate(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
	if (ops)
	{
		ops->rrr++;
		ops->total++;
	}
	write(1, "rrr\n", 4);
}
