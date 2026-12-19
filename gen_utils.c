/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:52:40 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 11:27:53 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

void	free_tr(void ***ptr)
{
	size_t	i;
	
	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
		free_db(ptr[i++]);
	free_db(ptr[i]);
	free(ptr);
}

void	free_db(void **ptr)
{
	size_t	i;

	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
		free(ptr[i++]);
	free(ptr[i]);
	free(ptr);
}

int	get_nparts(char *s, char c)
{
	size_t	i;
	int		nparts;

	i = 0;
	nparts = 1;
	if (!s)
		return (0);
	while (s[i] == c && s[i])
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (i < ft_strlen(s) - 1)
			if (s[i] == c && s[i + 1] != c)
				nparts++;
		i++;
	}
	return (nparts);
}

char	ft_isnum(char *s)
{
	while (*s)
	{
		if (*s == '-')
			s++;
		if (!*s || !ft_isdigit(*s))
			return (0);
		s++;
	}
	return (1);
}

int	ft_isflag(char *str)
{
	return (ft_strncmp(str, SIMP_ARG,
			MAX(ft_strlen(str), ft_strlen(SIMP_ARG))) == 0
		|| ft_strncmp(str, MEDI_ARG,
			MAX(ft_strlen(str), ft_strlen(MEDI_ARG))) == 0
		|| ft_strncmp(str, COMP_ARG,
			MAX(ft_strlen(str), ft_strlen(COMP_ARG))) == 0
		|| ft_strncmp(str, ADAP_ARG,
			MAX(ft_strlen(str), ft_strlen(ADAP_ARG))) == 0
		|| ft_strncmp(str, BENCH_ARG,
			MAX(ft_strlen(str), ft_strlen(BENCH_ARG))) == 0);
}

size_t	ft_sqrt(size_t n)
{
	size_t	i;

	i = 0;
	while (i * i < n && i < n / 2)
		i++;
	return (i);
}
