/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:30:37 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/30 16:10:22 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bench.h"
#include "ft_dprintf.h"

void	make_bench(t_container *c)
{
	char	*strategy;
	char	*algorithm;

	algorithm = NULL;
	strategy = NULL;
	if (c->stg == SIMPLE)
		strategy = "Simple";
	else if (c->stg == MEDIUM)
		strategy = "Medium";
	else if (c->stg == COMPLEX)
		strategy = "Complex";
	else if (c->stg == ADAPTIVE)
		strategy = "Adaptive";
	if (c->algo == SIMPLE_ALGO)
		algorithm = "O(n²)";
	else if (c->algo == MEDIUM_ALGO)
		algorithm = "O(n√n)";
	else if (c->algo == COMPLEX_ALGO)
		algorithm = "O(nlog n)";
	print_bench(c->disorder, strategy, algorithm, c->ops);
}

void	print_bench(double disorder, char *stg, char *comp, t_ops ops)
{
	ft_dprintf(2, "[bench] disorder: %f%%\n", disorder * 100);
	if (comp)
		ft_dprintf(2, "[bench] strategy: %s / %s\n", stg, comp);
	else
		ft_dprintf(2, "[bench] strategy: %s\n", stg);
	ft_dprintf(2, "[bench] total_ops: %u\n", ops.total);
	ft_dprintf(2, "[bench] sa: %u sb: %u ss: %u pa: %u pb: %u\n",
		ops.sa, ops.sb, ops.ss, ops.pa, ops.pb);
	ft_dprintf(2, "[bench] ra: %u rb: %u rr: %u rra: %u rrb: %u rrr: %u\n",
		ops.ra, ops.rb, ops.rr, ops.rra, ops.rrb, ops.rrr);
}
