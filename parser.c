/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:42 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 15:16:10 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	is_bench(char *arg)
{
	if (!arg)
		return (0);
	return (!ft_strncmp(arg, BENCH_ARG, MAX(ft_strlen(arg), ft_strlen(BENCH_ARG))));
}

static t_strategy	extract_strategy(char *str)
{
	if (ft_strncmp(str, SIMP_ARG,
			MAX(ft_strlen(str), ft_strlen(SIMP_ARG))) == 0)
		return (SIMPLE);
	else if (ft_strncmp(str, MEDI_ARG,
			MAX(ft_strlen(str), ft_strlen(MEDI_ARG))) == 0)
		return (MEDIUM);
	else if (ft_strncmp(str, COMP_ARG,
			MAX(ft_strlen(str), ft_strlen(COMP_ARG))) == 0)
		return (COMPLEX);
	else if (ft_strncmp(str, ADAP_ARG,
			MAX(ft_strlen(str), ft_strlen(ADAP_ARG))) == 0)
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

static char	**extract_nums(char ***args, size_t n_count)
{
	char **numbers;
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
		{
			if (ft_isnum(args[i - 1][j - 1]))
			{
				numbers[index++] = ft_strdup(args[i - 1][j - 1]);
				if (!numbers[index - 1])
				{
					while (--index)
						free(numbers[index - 1]);
					free(numbers);
					return (NULL);
				}
			}
		}
	}
	numbers[index] = NULL;
	return (numbers);

}

char	**parse_nums(char ***args)
{
	size_t	count;
	size_t	i;
	size_t	j;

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
