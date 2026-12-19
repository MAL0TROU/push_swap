/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:30:37 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:36:54 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bench.h"
#include "gen_utils.h"
#include "ft_printf.h"

void	make_bench(double disorder, t_strategy stg, t_ops ops, t_algo algo)
{
	char	*strategy;
	char	*algorithm;
	
	if (stg == SIMPLE)
		strategy = "Simple";
	else if (stg == MEDIUM)
		strategy = "Medium";
	else if (stg == COMPLEX)
		strategy = "Complex";
	else if (stg == ADAPTIVE)
		strategy = "Adaptive";
	if (algo == SIMPLE_ALGO)
		algorithm = "O(n²)";
	else if (algo == MEDIUM_ALGO)
		algorithm = "O(n√n)";
	else if (algo == COMPLEX_ALGO)
		algorithm = "O(nlog n)";
	print_bench(disorder, strategy, algorithm, ops);
}

void	print_bench(double disorder, char *stg, char *comp, t_ops ops)
{
	ft_dprintf(2, "[bench] disorder: %f%%\n", disorder * 100);
	ft_dprintf(2, "[bench] strategy: %s / %s\n", stg, comp);
	ft_dprintf(2, "[bench] total_ops: %d\n", ops.total);
	ft_dprintf(2, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n", ops.sa, ops.sb, ops.ss, ops.pa, ops.pb);
	ft_dprintf(2, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n", ops.ra, ops.rb, ops.rr, ops.rra, ops.rrb, ops.rrr);
}
