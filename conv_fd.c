/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conv_fd.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:05:49 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:31:27 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "conv.h"
#include "str.h"

static unsigned int	get_base_num_len(unsigned long n, unsigned int base)
{
	int	l;

	l = 1;
	while (n / base >= 1)
	{
		n /= base;
		l++;
	}
	return (l);
}

int	ft_dputptr(int fd, unsigned long n)
{
	if (n == 0)
		return (ft_dputstr(fd, "(nil)"));
	if (ft_dputstr(fd, "0x") == -1)
		return (-1);
	return (ft_dulputnbr_base(fd, n, LHEX_BASE) + 2);
}

int	ft_dllputnbr(int fd, long long n)
{
	size_t	size;
	char	result[33];

	size = 0;
	if (n <= 0)
	{
		if (n == LLONG_MIN)
			return (ft_dputstr(fd, "-9223372036854775808"));
		if (n == 0)
			return (ft_dputchar(fd, '0'));
		size++;
		n *= -1;
	}
	size += get_base_num_len(n, 10);
	result[size--] = '\0';
	while (n > 0)
	{
		result[size--] = n % 10 + 48;
		n /= 10;
	}
	if (size == 0)
		result[size--] = '-';
	return (ft_dputstr(fd, result));
}

int	ft_duiputnbr_base(int fd, unsigned int n, char *base)
{
	size_t	base_len;
	size_t	size;
	char	result[33];

	base_len = ft_strlen(base);
	if (base_len <= 1)
		return (-1);
	size = get_base_num_len(n, base_len);
	result[size--] = '\0';
	while (n > 0)
	{
		result[size--] = base[n % base_len];
		n /= base_len;
	}
	result[size] = base[n % base_len];
	return (ft_dputstr(fd, result));
}

int	ft_dulputnbr_base(int fd, unsigned long n, char *base)
{
	size_t	base_len;
	size_t	size;
	char	result[65];

	base_len = ft_strlen(base);
	if (base_len <= 1)
		return (-1);
	size = get_base_num_len(n, base_len);
	result[size--] = '\0';
	while (n > 0)
	{
		result[size--] = base[n % base_len];
		n /= base_len;
	}
	result[size] = base[n % base_len];
	return (ft_dputstr(fd, result));
}

int	ft_dfputnbr(int fd, double r, int prec)
{
	long long	int_part;
	long long	mantissa;
	int		ret;
	int		total;

	if (prec <= 0)
		prec = 1;
	int_part = (long long)r;
	mantissa = (long long)((r - int_part) * (double)ft_ullpower(10, prec));
	ret = 0;
	total = 0;
	ret = ft_dllputnbr(fd, int_part);
	if (ret == -1)
		return (ret);
	total += ret;
	ret = ft_dputchar(fd, '.');
	if (ret == -1)
		return (ret);
	total += ret;
	ret += ft_dllputnbr(fd, mantissa);
	if (ret == -1)
		return (ret);
	total += ret;
	return (total);
}
