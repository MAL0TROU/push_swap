/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_string.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:22:13 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/28 12:22:15 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_string.h"

int	ft_putstr(char *str)
{
	ssize_t	expected;
	ssize_t	resulted;

	if (!str)
		str = "(null)";
	expected = ft_strlen(str);
	resulted = write(1, str, expected);
	if (resulted != expected)
		return (-1);
	return (resulted);
}

int	ft_putchar(int c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}

int	ft_dputstr(int fd, char *str)
{
	ssize_t	expected;
	ssize_t	resulted;

	if (!str)
		str = "(null)";
	expected = ft_strlen(str);
	resulted = write(fd, str, expected);
	if (resulted != expected)
		return (-1);
	return (resulted);
}

int	ft_dputchar(int fd, int c)
{
	if (write(fd, &c, 1) != 1)
		return (-1);
	return (1);
}

char	*ft_strdup(const char *s)
{
	size_t	len;
	char	*dup;

	len = ft_strlen(s);
	dup = (char *)malloc((len + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	dup[len] = '\0';
	while (len--)
		dup[len] = s[len];
	return (dup);
}
