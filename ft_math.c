/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_math.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:19:16 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:20:39 by mhmichi          ###   ########.fr       */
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
