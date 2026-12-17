/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 15:47:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 18:30:44 by mhmichi          ###   ########.fr       */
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

void	complex_sort(t_stack *a, t_stack *b, t_ops *ops, t_algo *algo)
{
	size_t	i;
	size_t	j;
	size_t	len;
	size_t	bits;

	*algo = COMPLEX_ALGO;
	if (a->size < 3)
		return ;
	bits = get_bits(a->size - 1);
	i = 0;
	rank_elements(a);
	while (i++ < bits)
	{
		len = a->size;
		j = 0;
		while (j++ < len)
		{
			if ((a->top->rank >> (i - 1)) & 1)
				ra(a, ops);
			else
				pb(b, a, ops);
		}
		while (b->size)
			pa(a, b, ops);
	}
}
