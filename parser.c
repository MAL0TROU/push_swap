/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:42 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/14 14:52:20 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	ft_isflag(char *str)
{
	if (ft_strncmp(str, SIMP_ARG, MAX(ft_strlen(str), ft_strlen(SIMP_ARG))) == 0
		|| ft_strncmp(str, MEDI_ARG, MAX(ft_strlen(str), ft_strlen(MEDI_ARG))) == 0
		|| ft_strncmp(str, COMP_ARG, MAX(ft_strlen(str), ft_strlen(COMP_ARG))) == 0
		|| ft_strncmp(str, ADAP_ARG, MAX(ft_strlen(str), ft_strlen(ADAP_ARG))) == 0)
		return (1);
	else
		return (0);
}

static t_strategy	extract_strategy(char *str)
{
	if (ft_strncmp(str, SIMP_ARG, MAX(ft_strlen(str), ft_strlen(SIMP_ARG))) == 0)
		return (SIMPLE);
	else if (ft_strncmp(str, MEDI_ARG, MAX(ft_strlen(str), ft_strlen(MEDI_ARG))) == 0)
		return (MEDIUM);
	else if (ft_strncmp(str, COMP_ARG, MAX(ft_strlen(str), ft_strlen(COMP_ARG))) == 0)
		return (COMPLEX);
	else if (ft_strncmp(str, ADAP_ARG, MAX(ft_strlen(str), ft_strlen(ADAP_ARG))) == 0)
		return (ADAPTIVE);
	else
		return (INVALID_STG);
}

static int	get_flags(char **argv, int size, t_strategy *stg, int *bench)
{
	size_t	i;
	size_t	j;
	t_strategy	old_stg;

	i = -1;
	j = 0;
	while (++i < size)
	{
		if (ft_strncmp(argv[i], "--", 2) != 0)
			continue ;
		if (ft_strncmp(argv[i], BENCH_ARG, MAX(ft_strlen(argv[i]), ft_strlen(BENCH_ARG))) == 0)
		{
			if (*bench)
				return (-1);
			*bench = 1;
			continue ;
		}
		*stg = extract_strategy(argv[i]);
		if (j > 0 && old_stg != *stg)
		{
			*stg = INVALID_STG;
			break ;
		}
		old_stg = *stg;
		j++;
	}
	return (j);
}

static char	**handle_parse(char **argv, int count, size_t size)
{
	char	**strs;
	char	**parts;
	size_t	i;
	size_t	j;

	strs = (char **)malloc(sizeof(char *) * (size + 1));
	if (!strs)
		return (NULL);
	size = 0;
	i = 0;
	while (i < count)
	{
		parts = ft_split(argv[i], SPACE);
		if (!parts)
		{
			free_db(strs, size);
			return (NULL);
		}
		j = 0;
		while (parts[j])
		{
			if (!ft_isnum(parts[j]) && ft_isflag(parts[j]))
			{
				j++;
				continue ;
			}
			else if (!ft_isflag(parts[j]) && !ft_isnum(parts[j]))
			{
				free_db(parts, get_nparts(argv[i], SPACE));
				free_db(strs, size);
				return (NULL);
			}
			strs[size] = ft_strdup(parts[j]);
			if (!strs[size])
			{
				free_db(parts, get_nparts(argv[i], SPACE));
				free_db(strs, size);
				return (NULL);
			}
			j++;
			size++;
		}
		free_db((void **)parts, j);
		i++;
	}
	strs[size] = NULL;
	return (strs);

}

char	**parse(char **argv, int count, t_strategy *stg, int *size, int *bench)
{
	char	**parts;
	size_t	i;
	size_t	j;

	if (!argv || count <= 0)
		return (NULL);
	i = 0;
	*size = 0;
	while (i < count)
		*size += get_nparts(argv[i++], SPACE);
	j = get_flags(argv, *size, stg, bench);
	if (*stg == INVALID_STG)
		return (NULL);
	(*size) -= j;
	return (handle_parse(argv, count, *size));
}
