/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:42 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 17:04:00 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static t_strategy	extract_strategy(char *str)
{
	if (ft_strncmp(str, SIMP_ARG,
			max(ft_strlen(str), ft_strlen(SIMP_ARG))) == 0)
		return (SIMPLE);
	else if (ft_strncmp(str, MEDI_ARG,
			max(ft_strlen(str), ft_strlen(MEDI_ARG))) == 0)
		return (MEDIUM);
	else if (ft_strncmp(str, COMP_ARG,
			max(ft_strlen(str), ft_strlen(COMP_ARG))) == 0)
		return (COMPLEX);
	else if (ft_strncmp(str, ADAP_ARG,
			max(ft_strlen(str), ft_strlen(ADAP_ARG))) == 0)
		return (ADAPTIVE);
	else
		return (INVALID_STG);
}

t_strategy	parse_strategy(char ***args)
{
	size_t		i;
	size_t		j;
	size_t		k;
	t_strategy	stg;
	t_strategy	old_stg;

	i = 0;
	k = 0;
	stg = ADAPTIVE;
	while (args[i++])
	{
		j = 0;
		while (args[i - 1][j++])
		{
			if (ft_strncmp(args[i - 1][j - 1], "--", 2)
				|| is_bench(args[i - 1][j - 1]))
				continue ;
			stg = extract_strategy(args[i - 1][j - 1]);
			if (k > 0 && old_stg != stg)
				return (INVALID_STG);
			old_stg = stg;
			k++;
		}
	}
	return (stg);
}

static	int	dup_arg(char ***numbers, char *arg, size_t *index)
{
	if (!numbers || !(*numbers) || !arg)
		return (-1);
	if (ft_isnum(arg))
	{
		(*numbers)[(*index)++] = ft_strdup(arg);
		if (!(*numbers)[*index - 1])
		{
			while (--(*index))
				free((*numbers)[*index - 1]);
			free(*numbers);
			return (-1);
		}
	}
	return (0);
}

static char	**extract_nums(char ***args, size_t n_count)
{
	char	**numbers;
	size_t	i;
	size_t	j;
	size_t	index;

	numbers = (char **)malloc(sizeof(char *) * (n_count + 1));
	if (!numbers)
		return (NULL);
	i = 0;
	index = 0;
	while (args[i++])
	{
		j = 0;
		while (args[i - 1][j++])
			if (dup_arg(&numbers, args[i - 1][j - 1], &index) == -1)
				return (NULL);
	}
	numbers[index] = NULL;
	return (numbers);
}

char	**parse_nums(char ***args)
{
	size_t	count;
	size_t	i;
	size_t	j;
	char	**nums;

	if (!args)
		return (NULL);
	i = 0;
	count = 0;
	while (args[i++])
	{
		j = 0;
		while (args[i - 1][j++])
		{
			if (ft_isnum(args[i - 1][j - 1]))
				count++;
			else if (!ft_isflag(args[i - 1][j - 1]))
				return (NULL);
		}
	}
	return (extract_nums(args, count));
}
