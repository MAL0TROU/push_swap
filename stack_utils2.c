/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:27:44 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/27 16:57:15 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack_utils.h"
#include "push_swap.h"

static void	sort_two_stack(t_stack *s, t_ops *ops)
{
	if (!s || !ops || s->size != 2)
		return ;
	if (s->top->val > s->top->next->val)
		sa(s, ops);
}

static void	perform_ops(t_stack *s, t_ops *ops, int min, int max)
{
	if (!s || !ops)
		return ;
	if (max == 0)
		ra(s, ops);
	else if (max == 1)
		rra(s, ops);
	if ((max == 2 && min == 1)
		|| (max == 1 && min == 0)
		|| (max == 0 && min == 2))
		sa(s, ops);
}

static void	sort_three_stack(t_stack *s, t_ops *ops)
{
	size_t	min;
	size_t	max;

	min = 0;
	max = 0;
	if (s->top->next->val > s->top->val || s->top->prev->val > s->top->val)
	{
		if (s->top->next->val > s->top->prev->val)
			max = 1;
		else
			max = 2;
	}
	if (s->top->next->val < s->top->val || s->top->prev->val < s->top->val)
	{
		if (s->top->next->val < s->top->prev->val)
			min = 1;
		else
			min = 2;
	}
	perform_ops(s, ops, min, max);
}

void	sort_small_stack(t_stack *s, t_ops *ops)
{
	if (!s)
		return ;
	if (s->size <= 2)
		sort_two_stack(s, ops);
	else if (s->size == 3)
		sort_three_stack(s, ops);
	return ;
}

void	rank_elements(t_stack *s)
{
	size_t	count;
	size_t	i;
	t_node	*curr_i;
	t_node	*curr_j;

	curr_i = s->top;
	i = 0;
	while (curr_i && i < s->size)
	{
		count = 0;
		curr_j = curr_i->next;
		while (curr_j && curr_j != curr_i)
		{
			if (curr_j->val < curr_i->val)
				count++;
			curr_j = curr_j->next;
		}
		curr_i->rank = count;
		curr_i = curr_i->next;
		i++;
	}
}
