/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:56:15 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/09 10:16:30 by mhmichi          ###   ########.fr       */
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
			rb(s, ops);
		if ((max == 0 && min == 2) || (max == 2 && min == 1))
			sb(s, ops);
		if (max == 1)
			rrb(s, ops);
		if (max == 1 && (min == 0 || min == 2))
			sb(s, ops);
	}
}

static	size_t ft_sqrt(size_t	n)
{
	size_t	i;

	i = 0;
	while (i * i < n && i < n / 2)
		i++;
	if (i * i != n)
		i--;
	return (i);

}

void	medium_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	curr_i;
	size_t	buckets;
	size_t	i;
	size_t	j;

	i = 0;
	buckets = a->size / 3;
	while (i < buckets)
	{
		j = i;
		while (i++ < j + 3 && i < a->size)
			pb(b, a, ops);
		sort_small_stack(b, ops);
		while (i-- > j + 1)
			pa(a, b, ops);
		while (i++ < j + 3)
			ra(a, ops);
	}
	simple_sort(a, b, ops);
}
