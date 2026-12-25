/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conv_fd2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 16:15:24 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 18:00:45 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "conv.h"
#include "str.h"

static int	ft_print_float(int fd, long long int_part,
			long long mantissa, unsigned long long pow)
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
		ret += ft_dllputnbr(fd, (mantissa / pow) % 10);
		if (ret == -1)
			return (ret);
		total += ret;
		pow /= 10;
	}
	return (total);
}

int	ft_dfputnbr(int fd, double r, int prec)
{
	long long			int_part;
	long long			mantissa;
	int					ret;
	int					total;
	unsigned long long	pow;

	if (prec <= 0)
		prec = 1;
	pow = ft_ullpower(10, prec);
	int_part = (long long)r;
	mantissa = (long long)((r - int_part) * (double)pow);
	total = 0;
	ret = ft_print_float(fd, int_part, mantissa, pow);
	if (ret == -1)
		return (ret);
	total += ret;
	return (total);
}
