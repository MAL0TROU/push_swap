/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:02:18 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:06:17 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	parse_bench(char ***args)
{
	size_t	i;
	size_t	j;
	int		bench;

	i = 0;
	bench = 0;
	while (args[i++])
	{
		j = 0;
		while (args[i - 1][j++])
		{
			if (!is_bench(args[i - 1][j - 1]))
				continue ;
			else if (!bench)
				bench = 1;
			else
				return (-1);
		}
	}
	return (bench);
}

int	is_bench(char *arg)
{
	if (!arg)
		return (0);
	return (!ft_strncmp(arg, BENCH_ARG,
			max(ft_strlen(arg), ft_strlen(BENCH_ARG))));
}
