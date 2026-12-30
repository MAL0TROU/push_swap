/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:03:20 by oayache           #+#    #+#             */
/*   Updated: 2026/12/30 16:02:36 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	ft_overflow_check(long long num, char c, int sign)
{
	long long	limit;

	limit = INT_MAX;
	if (sign < 0)
		limit = -(long long)INT_MIN;
	if (num > limit / 10 || (num == limit / 10 && c - '0' > limit % 10))
		return (1);
	return (0);
}

static const char	*ft_int_start(const char *str, int *sign)
{
	while (*str >= 9 && *str <= 13)
		str++;
	*sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			*sign = -1;
		str++;
	}
	if (*str < '0' || *str > '9')
		return (NULL);
	return (str);
}

int	ft_parse_int(const char *str, int *value)
{
	const char	*digits;
	long long	res;
	int			sign;

	if (!str)
		return (0);
	digits = ft_int_start(str, &sign);
	if (!digits)
		return (0);
	res = 0;
	while (*digits >= '0' && *digits <= '9')
	{
		if (ft_overflow_check(res, *digits, sign))
			return (0);
		res = res * 10 + (*digits - '0');
		digits++;
	}
	if (*digits)
		return (0);
	*value = res * sign;
	return (1);
}
