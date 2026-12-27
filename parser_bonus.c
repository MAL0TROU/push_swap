/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:25:41 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 23:25:41 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser_bonus.h"

static char	***ft_split_args_bonus(int argc, char **argv)
{
	char	***args;
	size_t	i;

	if (argc < 2 || !argv)
		return (NULL);
	args = malloc(sizeof(char **) * ((size_t)argc));
	if (!args)
		return (NULL);
	i = 0;
	while (i < (size_t)(argc - 1))
	{
		args[i] = ft_split(argv[i + 1], SPACE);
		if (!args[i])
		{
			while (i > 0)
				free_db((void **)args[--i]);
			free(args);
			return (NULL);
		}
		i++;
	}
	args[i] = NULL;
	return (args);
}

static int	ft_validate_ints(char ***splited, t_args *args)
{
	size_t	i;
	size_t	j;
	int		tmp;

	i = 0;
	while (splited[i])
	{
		if (!splited[i][0])
			return (0);
		j = 0;
		while (splited[i][j])
		{
			if (!ft_parse_int(splited[i][j], &tmp))
				return (0);
			args->count++;
			j++;
		}
		i++;
	}
	return (1);
}

static int	ft_fill_ints(char ***splited, t_args *args)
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
			if (!ft_parse_int(splited[i][j], &args->numbers[k]))
				return (0);
			k++;
			j++;
		}
		i++;
	}
	return (!ft_has_duplicate(args->numbers, args->count));
}

int	ft_parse_bonus(int argc, char **argv, t_args *args)
{
	char	***splited;

	if (argc < 2)
		return (1);
	splited = ft_split_args_bonus(argc, argv);
	if (!splited)
		return (0);
	if (!ft_validate_ints(splited, args))
	{
		free_tr((void ***)splited);
		return (0);
	}
	args->numbers = malloc(sizeof(int) * args->count);
	if (!args->numbers || !ft_fill_ints(splited, args))
	{
		free(args->numbers);
		args->numbers = NULL;
		free_tr((void ***)splited);
		return (0);
	}
	free_tr((void ***)splited);
	return (1);
}

void	ft_clear_stack(t_stack *stack)
{
	t_node	*cur;

	if (!stack)
		return ;
	while (stack->top)
	{
		cur = stack->top;
		ft_lst_rmv(stack, cur);
		free(cur);
	}
}
