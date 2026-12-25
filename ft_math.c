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

unsigned long long	ft_ullpower(unsigned long long b, unsigned long long e)
{
	unsigned long long	res;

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
