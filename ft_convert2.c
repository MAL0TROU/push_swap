/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:47:07 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/28 12:47:11 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_convert.h"

static int	ft_print_float(int fd, long long int_part,
			long long mantissa, size_t pow)
{
	int	ret;
	int	total;

	total = 0;
	ret = ft_dllputnbr(fd, int_part);
	if (ret == -1)
		return (ret);
	total += ret;
	ret = ft_dputchar(fd, '.');
	if (ret == -1)
		return (ret);
	total += ret;
	pow /= 10;
	while (pow)
	{
		ret = ft_dllputnbr(fd, (mantissa / pow) % 10);
		if (ret == -1)
			return (ret);
		total += ret;
		pow /= 10;
	}
	return (total);
}

int	ft_dfputnbr(int fd, double r, int prec)
{
	long long	int_part;
	long long	mantissa;
	size_t		pow;
	int			sign;

	if (prec <= 0)
		prec = 1;
	sign = 1;
	if (r < 0)
	{
		if (ft_dputchar(fd, '-') == -1)
			return (-1);
		r = -r;
		sign = -sign;
	}
	pow = ft_ullpower(10, prec);
	int_part = (long long)r;
	mantissa = (long long)((r - int_part) * (double)pow);
	if (sign == -1)
		return (ft_print_float(fd, int_part, mantissa, pow) + 1);
	return (ft_print_float(fd, int_part, mantissa, pow));
}
