/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 11:56:15 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/11 16:56:20 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static	size_t ft_sqrt(size_t	n)
{
	size_t	i;

	i = 0;
	while (i * i < n && i < n / 2)
		i++;
	return (i);

}

static	rank_elements(t_stack *s)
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

static	push_chunks(t_stack *a, t_stack *b, t_ops *ops)
{
	size_t	num_chunks;
	size_t	chunk_index;
	size_t	i;

	num_chunks = ft_sqrt(a->size);
	chunk_index = 0;
	while (chunk_index < num_chunks)
	{
		i = 0;
		while (i < num_chunks)
		{
			if (!a->top)
				break ;
			if (a->top->rank >= chunk_index * num_chunks && a->top->rank < (chunk_index + 1) * num_chunks)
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

static void	sort(t_stack *a, t_stack *b, t_ops *ops)
{
	t_node	*curr;
	int	i;
	int	max;
	int	pos;
	int	rot;

	if (!b->top || b->size < 2)
		return ;
	while (b->size > 0)
	{
		i = 0;
		pos = 0;
		curr = b->top;
		max = b->top->val;
		while (i < b->size)
		{
			if (curr->val > max)
			{
				pos = i;
				max = curr->val;
			}
			i++;
			curr = curr->next;
		}
		rot = b->size - pos;
		if (pos < b->size / 2)
			while (pos--)
				rb(b, ops);
		else
			while (rot--)
				rrb(b, ops);
		pa(a, b, ops);
		pos = 0;
	}
}

void	medium_sort(t_stack *a, t_stack *b, t_ops *ops)
{
	rank_elements(a);
	push_chunks(a, b, ops);
	sort(a, b, ops);
}
