/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:16:29 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/26 18:48:25 by mhmichi          ###   ########.fr       */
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

static void	set_metadata(t_container *c, int *min_size)
{
	if (!c)
		return ;
	c->algo = SIMPLE_ALGO;
	if (c->stg != ADAPTIVE)
		*min_size = 0;
	else
		*min_size = 3;
}

void	simple_sort(t_container *c)
{
	t_node	*curr;
	int		min;
	size_t	pos;
	size_t	rot;
	int	min_size;

	set_metadata(c, &min_size);
	if (!c || !c->a.top || c->a.size < 2)
		return ;
	while (c->a.size > min_size)
	{
		pos = 0;
		get_min(&c->a, &min, &pos);
		rot = c->a.size - pos;
		if (pos < c->a.size / 2)
			while (pos--)
				ra(&c->a, &c->ops);
		else
			while (rot--)
				rra(&c->a, &c->ops);
		pb(&c->b, &c->a, &c->ops);
	}
	if (c->a.size > 0)
		sort_small_stack(&c->a, &c->ops);
	while (c->b.size > 0)
		pa(&c->a, &c->b, &c->ops);
}
