/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_string3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:22:30 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/28 12:22:37 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_string.h"

static char	*set_part(char **part, char del, char *s_ptr)
{
	char	*holder;

	while (*s_ptr && *s_ptr == del)
		s_ptr++;
	holder = s_ptr;
	if (!holder)
		return (NULL);
	s_ptr = ft_strchr(s_ptr, del);
	if (!s_ptr)
	{
		(*part) = (char *)malloc(sizeof(char) * (ft_strlen(holder) + 1));
		if (!(*part))
			return (NULL);
		ft_strlcpy((*part), holder, ft_strlen(holder) + 1);
		return (holder);
	}
	else
	{
		(*part) = (char *)malloc(sizeof(char) * (s_ptr - holder + 1));
		if (!(*part))
			return (NULL);
		ft_strlcpy((*part), holder, s_ptr - holder + 1);
		s_ptr++;
	}
	return (s_ptr);
}

static size_t	get_nparts(char *s, char c, size_t len)
{
	size_t	i;
	size_t	nparts;

	i = 0;
	nparts = 1;
	while (s[i] == c && s[i])
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (i < len - 1)
			if (s[i] == c && s[i + 1] != c)
				nparts++;
		i++;
	}
	return (nparts);
}

static void	free_char_dp(char **ptr, size_t elements)
{
	while (elements > 0)
		free(ptr[elements--]);
	free(ptr[elements]);
	free(ptr);
}

char	**ft_split(char const *s, char c)
{
	size_t	i;
	char	**parts;
	char	*s_ptr;
	size_t	nparts;

	if (!s)
		return (NULL);
	s_ptr = (char *)s;
	nparts = get_nparts((char *)s, c, ft_strlen(s));
	parts = (char **)malloc(sizeof(char *) * (nparts + 1));
	if (!parts)
		return (NULL);
	i = 0;
	while (i < nparts)
	{
		s_ptr = set_part(&parts[i], c, s_ptr);
		if (!s_ptr)
		{
			free_char_dp(parts, i);
			return (NULL);
		}
		i++;
	}
	parts[i] = NULL;
	return (parts);
}

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}
