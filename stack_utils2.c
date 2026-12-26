/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:28:37 by mhmichi           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2026/12/26 18:26:18 by mhmichi          ###   ########.fr       */
=======
/*   Updated: 2026/12/26 20:21:00 by oayache          ###   ########.fr       */
>>>>>>> refs/remotes/origin/main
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

char	is_valid_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*s;

	if (!stack)
		return (0);
	if (!stack->top || !stack->size)
		return (0);
	current = stack->top;
	while (current->next != stack->top)
	{
		s = current->next;
		while (s->next != current)
		{
			if (s->val == current->val)
				return (0);
			s = s->next;
		}
		if (s->val == current->val)
			return (0);
		current = current->next;
	}
	return (1);
}

t_stack	*to_stack(char **strs)
{
	t_stack	*stack;
	size_t	i;

	if (!strs)
		return (NULL);
	i = 0;
	while (strs[i])
		i++;
	if (i == 0)
		return (NULL);
	stack = malloc(sizeof(t_stack));
	if (!stack)
		return (NULL);
	stack->top = NULL;
	stack->size = 0;
	if (!convert_to_stack(strs, stack, i))
		return (NULL);
	rank_elements(stack);
	return (stack);
}
