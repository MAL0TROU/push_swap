/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_op_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:47:03 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/17 14:26:52 by codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	ra(t_stack *stack)
{
	rotate(stack, NULL);
}

void	rb(t_stack *stack)
{
	rotate(stack, NULL);
}

void	rr(t_stack *stack_a, t_stack *stack_b)
{
	int	did_a;
	int	did_b;

	did_a = rotate(stack_a, NULL);
	did_b = rotate(stack_b, NULL);
	if (!did_a && !did_b)
		return ;
}
