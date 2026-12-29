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
	if (!rotate(stack, ops))
		return ;
	if (ops)
		ops->ra++;
	write(1, "ra\n", 3);
}

void	rb(t_stack *stack, t_ops *ops)
{
	if (!rotate(stack, ops))
		return ;
	if (ops)
		ops->rb++;
	write(1, "rb\n", 3);
}

void	rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops)
{
	int	did_a;
	int	did_b;

	did_a = rotate(stack_a, NULL);
	did_b = rotate(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
	if (ops)
	{
		ops->rr++;
		ops->total++;
	}
	write(1, "rr\n", 3);
}
