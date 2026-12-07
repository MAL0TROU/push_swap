/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/06 12:13:40 by mhmichi          ###   ########.fr       */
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
	size_t	rot_j; // rotations holder for the iterator j
	size_t	rots; // rotations counter
	// the 2 following vars are used to efficiently sort a <=3 elements stack.
	size_t	min; // index of the minumum element (This variable is also used to hold the minumum of a >3 elements stack)  
	size_t	max; // index of the maximum element
	size_t	size; // how much is the size of each half or the stack.
	t_node	*curr_i; // iterator starting from the next ptr
	t_node	*curr_j; // iterator starting from the prev ptr

	while (a->size > 3) // regular simple sort
	{
		if (a->size % 2 == 0)
			size = (a->size - 1) / 2 + 1; // -1 because we do not count the top, and +1 to include the element that is at the exact half of the stack excluding the top
		else
			size = (a->size - 1) / 2; // -1 because we do not count the top.
		min = a->top->val; // let the minimum be the top
		// init the iterators
		curr_i = a->top->next;
		curr_j = a->top->prev;
		// init the rotations counters
		rots = 1; // set to 1 because we do not start at the top.
		rot_i = 0;
		rot_j = 0;
		while (curr_i && curr_j && (curr_i != a->top || curr_j != a->top) && size--) // iterate through the two halves of the stack
		{
			//printf("i = %d | j = %d | min = %d\n", curr_i->val, curr_j->val, min);
			// if we encounter a minimum
			if (curr_i->val < min || curr_j->val < min)
			{
				// choose the minumum of both halves
				if (curr_i->val < curr_j->val)
				{
					min = curr_i->val;
					rot_i = rots;
				
				}
				else if (curr_i-> val > curr_j->val)
				{
					min = curr_j->val;
					rot_j = rots;
				}
				else // if both are equal just choose one
				{
					min = curr_i->val;
					rot_i = rots;
				}
			}
			rots++; // increment the rotations counter
			//printf("ROT = %d\n", rots);
			// increment the iterators
			curr_i = curr_i->next;
			curr_j = curr_j->prev;
		}
		//printf("rot_i = %d | rot_j = %d\n", rot_i, rot_j);
		if (rot_i > rot_j || rot_i == 0)
		{
			while (rot_j--)
				rra(a, ops);
		}
		else if (rot_j > rot_i || rot_j == 0)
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
