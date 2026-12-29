/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:46:49 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/29 14:29:19 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

void	pa(t_stack *stack_a, t_stack *stack_b)
{
	push(stack_a, stack_b, NULL);
}

void	pb(t_stack *stack_b, t_stack *stack_a)
{
	push(stack_b, stack_a, NULL);
}
