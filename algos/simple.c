/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/05 18:18:44 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	size_t	rot_i;
	size_t	rot_j;
	size_t	rots;
	size_t	min;
	size_t	max;
	size_t	size;
	t_node	*curr_i;
	t_node	*curr_j;

	while (a->size > 3)
	{
		size = a->size / 2 + 1;
		min = a->top->val;
		curr_i = a->top->next;
		curr_j = a->top->prev;
		rots = 1;
		rot_i = 0;
		rot_j = 0;
		while (curr_i && curr_j && (curr_i != a->top || curr_j != a->top) && size--)
		{
			//printf("i = %d | j = %d | min = %d\n", curr_i->val, curr_j->val, min);
			if (curr_i->val < min || curr_j->val < min)
			{
				if (curr_i->val < curr_j->val)
				{
					min = curr_i->val;
					rot_i = rots;
				
				}
				else
				{
					min = curr_j->val;
					rot_j = rots;
				}
			}
			rots++;
			//printf("ROT = %d\n", rots);
			curr_i = curr_i->next;
			curr_j = curr_j->prev;
		}
		//printf("rot_i = %d | rot_j = %d\n", rot_i, rot_j);
		if ((rot_i - rot_j == rot_i || rot_i > rot_j) && rot_i > 0)
		{
			while (rot_i--)
				ra(a, ops);
		}
		else if ((rot_j - rot_i == rot_j || rot_j > rot_i) && rot_j > 0)
		{
			while (rot_j--)
				rra(a, ops);
		}
		pb(b, a, ops);
	}
	if (a->size <= 3 && a->size)
	{
		min = 0;
		max = 0;
		if (a->top->next->val > a->top->val || a->top->prev->val > a->top->val)
		{
			if (a->top->next->val > a->top->prev->val)
				max = 1;
			else
				max = 2;
		}
		if (a->top->next->val < a->top->val || a->top->prev->val < a->top->val)
		{
			if (a->top->next->val < a->top->prev->val)
				min = 1;
			else
				min = 2;
		}
		if (max == 0)
			ra(a, ops);
		if ((max == 0 && min == 2) || (max == 2 && min == 1))
			sa(a, ops);
		if (max == 1)
			rra(a, ops);
		if (max == 1 && (min == 0 || min == 2))
			sa(a, ops);
	}
	while (b->size > 0)
		pa(a, b, ops);
}
