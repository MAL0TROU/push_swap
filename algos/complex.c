/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:47:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/10 19:06:11 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"


static void	sort_b(t_stack *a, t_stack *b, t_ops *ops);
static void	sort_a(t_stack *a, t_stack *b, t_ops *ops);

static void	rank_elements(t_stack *s)
{
	int	count;
	int	i;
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

static void	sort_a(t_stack *a, t_stack *b, t_ops *ops, size_t size)
{
	int	pivot_rank;
	t_node	*pivot;
	int	rot;

	if (size <= 3)
	{
		sort_small_stack(a, ops);
		return ;
	}
	rank_elements(a);
	pivot_rank = a->size / 2;
	pivot = a->top->next;
	while (pivot && pivot != a->top)
	{
		if (pivot->rank == pivot_rank)
			break ;
		pivot = pivot->next;
	}
	rot = 0;
	while (rot < a->size)
	{
		while (a->top && pivot && a->top->rank <= pivot->rank)
			pb(b, a, ops);
		if (a->size <= 3)
			break ;
		ra(a, ops);
		rot++;
	}
	while (rot--)
		rra(a, ops);
	sort_a(a, b, ops);
	sort_b(a, b, ops);
}

static void	sort_b(t_stack *a, t_stack *b, t_ops *ops)
{
	int	pivot_rank;
	t_node	*pivot;
	int	rot;

	if (!b->top || b->size == 0)
		return ;
	rank_elements(b);
	pivot_rank = b->size / 2;
	pivot = b->top->next;
	while (pivot && pivot != b->top)
	{
		if (pivot->rank == pivot_rank)
			break ;
		pivot = pivot->next;
	}
	rot = 0;
	while (rot < b->size)
	{
		while (b->top && pivot && b->top->rank >= pivot->rank)
			pa(a, b, ops);
		if (!b->top || b->size == 0)
			break ;
		rb(b, ops);
		rot++;
	}
	while (rot--)
		rrb(b, ops);
	sort_a(a, b, ops);
}

void	complex_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	sort_a(a, b, ops);
}
