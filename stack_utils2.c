/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:28:37 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/26 20:54:23 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

void	ft_lstclear(t_stack *stack)
{
	t_node	*current;

	if (!stack)
		return ;
	while (stack->top)
	{
		current = stack->top;
		ft_lst_rmv(stack, current);
		free(current);
	}
}

void	ft_stack_init(t_stack *s)
{
	s->top = NULL;
	s->size = 0;
}
