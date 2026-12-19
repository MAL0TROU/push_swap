/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 18:13:36 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static	void	get_min(t_stack *a, int *min, size_t *pos)
{
	size_t	i;
	t_node	*curr;

	i = 0;
	*pos = 0;
	*min = a->top->val;
	curr = a->top;
	while (i < a->size)
	{
		if (curr->val < *min)
		{
			*pos = i;
			*min = curr->val;
		}
		i++;
		curr = curr->next;
	}
}

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops, t_algo *algo)
{
	t_node	*curr;
	int		min;
	size_t	pos;
	size_t	rot;

	*algo = SIMPLE_ALGO;
	if (!a->top || a->size < 2)
		return ;
	while (a->size > 3)
	{
		pos = 0;
		get_min(a, &min, &pos);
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
		pa(a, b, ops);
}
