/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:02:18 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/18 21:12:13 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	is_bench(char *arg)
{
	if (!arg)
		return (0);
	return (!ft_strncmp(arg, BENCH_ARG, MAX(ft_strlen(arg), ft_strlen(BENCH_ARG))));
}

int	parse_bench(char ***args)
{
	size_t	i;
	size_t	j;
	int	bench;

	i = 0;
	j = 0;
	bench = 0;
	while (args[i])
	{
		while (args[i++][j++])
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
