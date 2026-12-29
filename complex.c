/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:47:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/18 16:33:06 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static size_t	get_bits(size_t n)
{
	size_t	bits;

	bits = 0;
	while (n)
	{
		bits++;
		n >>= 1;
	}
	return (bits);
}

void	complex_sort(t_container *c)
{
	size_t	i;
	size_t	j;
	size_t	len;
	size_t	bits;

	if (!c || !c->a.top || c->a.size < 2)
		return ;
	c->algo = COMPLEX_ALGO;
	bits = get_bits(c->a.size - 1);
	i = 0;
	while (i++ < bits)
	{
		len = c->a.size;
		j = 0;
		while (j++ < len)
		{
			if ((c->a.top->rank >> (i - 1)) & 1)
				ra(&c->a, &c->ops);
			else
				pb(&c->b, &c->a, &c->ops);
		}
		while (c->b.size)
			pa(&c->a, &c->b, &c->ops);
	}
}
