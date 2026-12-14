/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:00:42 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/12 16:33:52 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	get_strategy(char **argv, int size, t_strategy *stg, int *bench)
{
	size_t	i;
	size_t	j;
	t_strategy	old_stg;

	i = -1;
	j = 0;
	while (++i < *size)
	{
		if (ft_strncmp(argv[i], "--", MIN(ft_strlen(argv[i]), 2)) != 0)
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

char	**parse(char **argv, int count, size_t size)
{
	char	**strs;
	size_t	i;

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
			if (!ft_isnum(parts[j]))
			{
				j++;
				continue ;
			}
			strs[*size] = ft_strdup(parts[j]);
			if (!strs[*size])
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

char	**parse_handler(char **argv, int count, t_strategy *stg, int *size, int *bench)
{
	char	**strs;
	char	**parts;
	size_t	i;
	size_t	j;

	if (!argv || count <= 0)
		return (NULL);
	i = 0;
	*size = 0;
	while (i < count)
		*size += get_nparts(argv[i++], SPACE);
	j = get_strategy(argv, size, stg, bench);
	if (*stg == INVALID_STG)
		return (NULL);
	(*size) -= j;
	strs = parse(argv, count, *size);
	return (strs);
}
