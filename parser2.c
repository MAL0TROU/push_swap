/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 21:02:18 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 15:16:01 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	parse_bench(char ***args)
{
	size_t	i;
	size_t	j;
	int	bench;

	i = 0;
	bench = 0;
	while (args[i++])
	{
		j = 0;
		while (args[i- 1][j++])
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
