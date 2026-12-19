/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 11:58:06 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:04:40 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "str.h"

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
