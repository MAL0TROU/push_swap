/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrotate_op_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:10 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 14:26:52 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	rra(t_stack *stack)
{
	rrotate(stack, NULL);
}

void	rrb(t_stack *stack)
{
	rrotate(stack, NULL);
}

void	rrr(t_stack *stack_a, t_stack *stack_b)
{
	int	did_a;
	int	did_b;

	did_a = rrotate(stack_a, NULL);
	did_b = rrotate(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
}
