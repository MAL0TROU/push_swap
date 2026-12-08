/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/08 13:56:15 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

// This is a O(n^2) algorithm.
// Apparently it is just selection sort, select the minimum in stack A and push it to stack B
// Then push everything bak from stack B to stack A.
// Voila, stack A is sorted.
void	simple_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	size_t	rot_i; // rotations holder for the iterator i
	size_t	rots; // rotations counter
	// the 2 following vars are used to efficiently sort a <=3 elements stack.
	size_t	min; // index of the minumum element (This variable is also used to hold the minumum of a >3 elements stack)  
	size_t	max; // index of the maximum element
	t_node	*curr_i; // iterator starting from the next ptr

	while (a->size > 3) // regular simple sort
	{
		min = a->top->val; // let the minimum be the top
		// init the iterators
		curr_i = a->top->next;
		// init the rotations counters
		rots = 1; // set to 1 because we do not start at the top.
		rot_i = 0;
		while (curr_i && curr_i != a->top)
		{
			//printf("i = %d | j = %d | min = %d\n", curr_i->val, curr_j->val, min);
			// if we encounter a minimum
			if (curr_i->val < min)
			{
				// choose the minumum of both halves
				if (curr_i->val < min)
				{
					min = curr_i->val;
					rot_i = rots;
				}
			}
			rots++; // increment the rotations counter
			//printf("ROT = %d\n", rots);
			// increment the iterators
			curr_i = curr_i->next;
		}
		//printf("rot_i = %d | rots = %d\n", rot_i, rots);
		if (rots - rot_i < a->size / 2)
		{
			rots -= rot_i;
			while (rots--)
				rra(a, ops);
		}
		else
		{
			while (rot_i--)
				ra(a, ops);
		}
		pb(b, a, ops);
	}
	// Sort for a <=3 elements stack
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
