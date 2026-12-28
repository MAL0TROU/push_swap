/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_math.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:19:16 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/27 20:39:05 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_math.h"

size_t	ft_sqrt(size_t n)
{
	size_t	i;

	i = 0;
	while (i * i < n)
		i++;
	if (i * i > n)
		return (i - 1);
	return (i);
}

size_t	ft_ullpower(size_t b, size_t e)
{
	size_t	res;

	res = 1;
	while (e--)
		res *= b;
	return (res);
}
