/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:52:40 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/14 14:52:55 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

void	free_db(void **ptr, size_t size)
{
	while (size > 0)
		free(ptr[--size]);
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