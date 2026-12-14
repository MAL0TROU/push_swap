/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:47:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/14 14:15:32 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static void	rank_elements(t_stack *s)
{
	int	count;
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

void	complex_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	size_t	x;
	size_t	i;
	size_t	j;
	size_t	len;
	size_t	bits;

	if (a->size < 2)
		return ;
	x = a->size - 1;
	bits = 0;
	i = 0;
	while (x) // we just need the max ranks (size - 1) why tf we ranked the elements if we didn't use it
	{
		bits++;
		x >>= 1;
	}
	rank_elements(a);
	while (i < bits)
	{
		n++;
		max /= 2;
	}
	x = 0;
	while (n--)
	{
		size = a->size;
		while (size--)
		len = a->size;
		j = 0;
		while (j < len) //len cause when pb() the size of a is decremented and we need the old size so that's why sa7bi ch3ayr
		{
			if ((a->top->rank >> i) & 1)
				ra(a, ops);
			else
				pb(b, a, ops);
			j++;
		}
		while (b->size)
			pa(a, b, ops);
		i++;
	}
}
