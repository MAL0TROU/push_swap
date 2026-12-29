/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:05:10 by oayache           #+#    #+#             */
/*   Updated: 2026/12/29 13:30:17 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	ft_strategy_extractor(const char *str, t_container *c)
{
	int			tmp;

	if (!c->bench && ft_strcmp(str, BENCH_ARG) == 0)
		c->bench = 1;
	else if (ft_strcmp(str, SIMP_ARG) == 0)
		c->stg = SIMPLE;
	else if (ft_strcmp(str, COMP_ARG) == 0)
		c->stg = COMPLEX;
	else if (ft_strcmp(str, MEDI_ARG) == 0)
		c->stg = MEDIUM;
	else if (ft_strcmp(str, ADAP_ARG) == 0)
		c->stg = ADAPTIVE;
	else if (ft_parse_int(str, &tmp))
		c->count++;
	else
	{
		c->stg = INVALID_STG;
		return (0);
	}
	return (1);
}

static int	ft_validate_args(char ***splited, t_container *c)
{
	int	i;
	int	j;

	i = 0;
	while (splited[i])
	{
		j = 0;
		if (!splited[i][j])
		{
			free_tr((void ***)splited);
			return (0);
		}
		while (splited[i][j])
		{
			if (ft_strategy_extractor(splited[i][j], c) == 0)
			{
				free_tr((void ***)splited);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

static int	ft_fill_validate(char ***splited, t_container *c)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = 0;
	k = 0;
	while (splited[i])
	{
		j = 0;
		while (splited[i][j])
		{
			if (ft_parse_int(splited[i][j], &c->numbers[k]))
				k++;
			j++;
		}
		i++;
	}
	return (!ft_has_duplicate(c->numbers, c->count));
}

int	ft_parse_args(int argc, char **argv, t_container *c)
{
	char	***splited;

	if (argc < 2)
		return (1);
	splited = split_args(argc - 1, &argv[1]);
	if (!splited)
		return (0);
	if (!ft_validate_args(splited, c))
		return (0);
	if (c->count > 0)
	{
		c->numbers = malloc(sizeof(int) * c->count);
		if (!c->numbers)
		{
			free_tr((void ***)splited);
			return (0);
		}
	}
	if (!ft_fill_validate(splited, c))
	{
		free_tr((void ***)splited);
		return (0);
	}
	free_tr((void ***)splited);
	return (1);
}
