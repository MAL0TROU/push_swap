/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:47:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/12 14:20:58 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

void	complex_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*curr;
	int	max;
	size_t	size;
	int	x;
	int	n;

	curr = a->top->next;
	max = a->top->val;
	while (curr && curr != a->top)
	{
		if (curr->val > max)
			max = curr->val;
		curr = curr->next;
	}
	n = 0;
	while (max)
	{
		n++;
		max /= 2;
	}

	x = 0;
	while (n--)
	{
		size = a->size;
		while (size--)
		{
			if ((a->top->val >> x) & 1)
				ra(a, ops);
			else
				pb(b, a, ops);
		}
		while (b->size)
			pa(a, b, ops);
		x++;
	}
}
