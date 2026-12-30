/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:56:15 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/30 14:50:17 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "ft_math.h"

static void	push_chunks(t_stack *a, t_stack *b, t_ops *ops, size_t num_chunks)
{
	size_t	chunk_index;
	size_t	i;
	size_t	chunk_size;

	chunk_index = 0;
	chunk_size = num_chunks;
	while (chunk_index < num_chunks)
	{
		i = 0;
		while (i < chunk_size)
		{
			if (!a->top)
				break ;
			if (a->top->rank >= chunk_index * chunk_size
				&& a->top->rank < (chunk_index + 1) * chunk_size)
			{
				pb(b, a, ops);
				i++;
			}
			else
				ra(a, ops);
		}
		chunk_index++;
	}
}

static void	get_max(t_stack *b, int *max, size_t *pos)
{
	size_t	i;
	t_node	*curr;

	i = 0;
	curr = b->top;
	*max = b->top->val;
	*pos = 0;
	while (i < b->size)
	{
		if (curr->val > *max)
		{
			*pos = i;
			*max = curr->val;
		}
		i++;
		curr = curr->next;
	}
}

static void	sort(t_stack *a, t_stack *b, t_ops *ops)
{
	int		max;
	size_t	pos;
	size_t	rot;

	if (!b->top)
		return ;
	while (b->size > 0)
	{
		pos = 0;
		get_max(b, &max, &pos);
		rot = b->size - pos;
		if (pos < b->size / 2)
			while (pos--)
				rb(b, ops);
		else
			while (rot--)
				rrb(b, ops);
		pa(a, b, ops);
	}
}

void	medium_sort(t_container *c)
{
	size_t	num_chunks;

	if (!c || !c->a.top || c->a.size < 2)
		return ;
	c->algo = MEDIUM_ALGO;
	num_chunks = ft_sqrt(c->a.size);
	if (num_chunks * num_chunks < c->a.size)
		num_chunks++;
	push_chunks(&c->a, &c->b, &c->ops, num_chunks);
	sort(&c->a, &c->b, &c->ops);
}
