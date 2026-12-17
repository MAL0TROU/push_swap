/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:42 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/17 14:26:52 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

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

static int	get_flags(char **argv, int size, t_strategy *stg)
{
	size_t		i;
	size_t		j;
	size_t		part_index;
	t_strategy	old_stg;
	char		**splited;

	i = 0;
	j = 0;
	while (i < size)
	{
		splited = ft_split(argv[i], ' ');
		if (!splited)
			break ;
		part_index = 0;
		while (splited[part_index])
		{
			if (ft_strncmp(splited[part_index], "--", 2)
				|| !ft_strncmp(splited[part_index], BENCH_ARG,
					MAX(ft_strlen(splited[part_index]), ft_strlen(BENCH_ARG))))
			{
				part_index++;
				continue ;
			}
			*stg = extract_strategy(splited[part_index]);
			if (j > 0 && old_stg != *stg)
			{
				*stg = INVALID_STG;
				break ;
			}
			old_stg = *stg;
			j++;
			part_index++;
		}
		free_db(splited, part_index);
		i++;
	}
	return (j);
}

static void	*process_part(char *argv_i, char **parts,
			char **strs, size_t *strs_size)
{
	size_t	part_index;

	part_index = 0;
	while (parts[part_index++])
	{
		if (!ft_isnum(parts[part_index - 1])
			&& ft_isflag(parts[part_index - 1]))
			continue ;
		else if (!ft_isnum(parts[part_index - 1])
			&& !ft_isflag(parts[part_index - 1]))
		{
			free_db(parts, get_nparts(argv_i, SPACE));
			free_db(strs, *strs_size);
			return (NULL);
		}
		strs[(*strs_size)++] = ft_strdup(parts[part_index - 1]);
		if (!strs[*strs_size - 1])
		{
			free_db(parts, get_nparts(argv_i, SPACE));
			free_db(strs, *strs_size - 1);
			return (NULL);
		}
	}
	free_db((void **)parts, part_index - 1);
	return ((void *)argv_i);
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
		if (!process_part(argv[i], parts, strs, &size))
			return (NULL);
		i++;
	}
	strs[size] = NULL;
	return (strs);
}

char	**parse(char **argv, int count, t_strategy *stg, int *size)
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
	j = get_flags(argv, count, stg);
	if (*stg == INVALID_STG)
		return (NULL);
	(*size) -= j;
	return (handle_parse(argv, count, *size));
}
