/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:05:10 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 14:25:25 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

void	ft_free_split_args(char ***ptr)
{
	size_t	i;

	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
	{
		ft_free_db(ptr[i]);
		i++;
	}
	free(ptr);
}

int	ft_strategy_extractor(const char *str, t_args *args)
{
	int			tmp;

	if (ft_strcmp(str, "--bench") == 0)
		args->bench = 1;
	else if (ft_strcmp(str, "--simple") == 0)
		args->strategy = SIMPLE;
	else if (ft_strcmp(str, "--complex") == 0)
		args->strategy = COMPLEX;
	else if (ft_strcmp(str, "--medium") == 0)
		args->strategy = MEDIUM;
	else if (ft_parse_int(str, &tmp))
		args->count++;
	else
		return (0);
	return (1);
}

int	ft_validate_args(char ***splited, t_args *args)
{
	int	i;
	int	j;

	i = 0;
	while (splited[i])
	{
		j = 0;
		while (splited[i][j])
		{
			if (ft_strategy_extractor(splited[i][j], args) == 0)
			{
				ft_free_split_args(splited);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_fill_validate(char ***splited, t_args *args)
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
			{
				k++;
				if (j < i && args->numbers[i] == args->numbers[j])
					return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_parse_args(int argc, char **argv, t_args *args)
{
	char	***splited;

	if (argc < 2)
		return (1);
	splited = ft_split_args(argc, argv);
	if (!splited)
		return (0);
	if (!ft_validate_args(splited, args))
		return (0);
	if (args->count > 0)
	{
		args->numbers = malloc(sizeof(int) * args->count);
		if (!args->numbers)
		{
			ft_free_split_args(splited);
			return (0);
		}
	}
	if (!ft_fill_validate(splited, args))
	{
		ft_free_split_args(splited);
		return (0);
	}
	ft_free_split_args(splited);
	return (1);
}
