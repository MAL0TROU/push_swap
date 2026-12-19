/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:30:37 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 20:03:32 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bench.h"
#include "gen_utils.h"

int	get_bench_status(char **argv, int count)
{
	int	i;
	int	ret;
	int	part_index;
	char	**parts;
	
	if (!argv || !argv[0] || count <= 0)
		return (0);
	ret = 0;
	i = 0;
	while (i < count)
	{
		parts = ft_split(argv[i], SPACE);
		if (!parts)
			break ;
		part_index = 0;
		while (parts[part_index])
		{
			if (!ft_strncmp(parts[part_index], BENCH_ARG,
					MAX(ft_strlen(parts[part_index]), ft_strlen(BENCH_ARG))))
			{
				if (ret)
					return (0);
				ret = 1;
			}
			part_index++;
		}
		free_db(parts, part_index);
		i++;
	}
	return (ret);
}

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
	dprintf(2, "[bench] disorder: %.2f%%\n", disorder * 100);
	dprintf(2, "[bench] strategy: %s / %s\n", stg, comp);
	dprintf(2, "[bench] total_ops: %zu\n", ops.total);
	dprintf(2, "[bench] sa: %zu sb: %zu ss: %zu pa: %zu pb: %zu\n", ops.sa, ops.sb, ops.ss, ops.pa, ops.pb);
	dprintf(2, "[bench] ra: %zu rb: %zu rr: %zu rra: %zu rrb: %zu rrr: %zu\n", ops.ra, ops.rb, ops.rr, ops.rra, ops.rrb, ops.rrr);
}
