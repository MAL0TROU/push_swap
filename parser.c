/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:05:10 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 18:23:13 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	ft_strategy_extractor(const char *str, t_args *args)
{
	int			tmp;

	if (ft_strcmp(str, BENCH_ARG) == 0)
		args->bench = 1;
	else if (ft_strcmp(str, SIMP_ARG) == 0)
		args->strategy = SIMPLE;
	else if (ft_strcmp(str, COMP_ARG) == 0)
		args->strategy = COMPLEX;
	else if (ft_strcmp(str, MEDI_ARG) == 0)
		args->strategy = MEDIUM;
	else if (ft_strcmp(str, ADAP_ARG) == 0)
		args->strategy = ADAPTIVE;
	else if (ft_parse_int(str, &tmp))
		args->count++;
	else
		return (0);
	return (1);
}

static int	ft_validate_args(char ***splited, t_args *args)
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
			if (ft_strategy_extractor(splited[i][j], args) == 0)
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

static int	ft_fill_validate(char ***splited, t_args *args)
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
			if (ft_parse_int(splited[i][j], &args->numbers[k]))
				k++;
			j++;
		}
		i++;
	}
	return (!ft_has_duplicate(args->numbers, args->count));
}

int	ft_parse_args(int argc, char **argv, t_args *args)
{
	char	***splited;

	if (argc < 2)
		return (1);
	splited = split_args(argc - 1, &argv[1]);
	if (!splited)
		return (0);
	if (!ft_validate_args(splited, args))
		return (0);
	if (args->count > 0)
	{
		args->numbers = malloc(sizeof(int) * args->count);
		if (!args->numbers)
		{
			free_tr((void ***)splited);
			return (0);
		}
	}
	if (!ft_fill_validate(splited, args))
	{
		free_tr((void ***)splited);
		return (0);
	}
	free_tr((void ***)splited);
	return (1);
}
