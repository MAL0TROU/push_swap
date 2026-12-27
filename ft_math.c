/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_math.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:19:16 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:04:23 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_math.h"

size_t	ft_sqrt(size_t n)
{
	size_t	i;

	i = 0;
	while (i * i < n && i < n / 2)
		i++;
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

long long	max(long long a, long long b)
{
	if (a > b)
		return (a);
	return (b);
}

long long	min(long long a, long long b)
{
	if (a < b)
		return (a);
	return (b);
}
