/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/09 10:24:03 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static void	sort_small_stack(t_stack *s, t_ops *ops)
{
	size_t	min;
	size_t	max;

	if (s->size <= 3 && s->size)
	{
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
		if (max == 0)
			ra(s, ops);
		if ((max == 0 && min == 2) || (max == 2 && min == 1))
			sa(s, ops);
		if (max == 1)
			rra(s, ops);
		if (max == 1 && (min == 0 || min == 2))
			sa(s, ops);
	}
}

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*curr;
	int	i;
	int	min;
	int	pos;
	int	rot;

	if (!a->top || a->size < 2)
		return ;
	while (a->size > 3)
	{
		i = 0;
		pos = 0;
		curr = a->top;
		min = a->top->val;
		while (i < a->size)
		{
			if (curr->val < min)
			{
				pos = i;
				min = curr->val;
			}
			i++;
			curr = curr->next;
		}
		rot = a->size - pos;
		if (pos < a->size / 2)
			while (pos--)
				ra(a, ops);
		else
			while (rot--)
				rra(a, ops);
		pb(b, a, ops);
		pos = 0;
	}
	sort_small_stack(a, ops);
	while (b->size > 0)
		pa(a, b ,ops);
}
