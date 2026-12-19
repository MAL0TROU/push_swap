/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:05:14 by mhmichi           #+#    #+#             */
/*   Updated: 2026/11/04 09:32:31 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "stdlib.h"

int	ft_overflow_check(long res, char c)
{
	int	digit;

	digit = c - 48;
	if ((res > INT_MAX / 10) || (res == INT_MAX / 10 && digit >= INT_MAX % 10))
		return (1);
	return (0);
}
int	ft_atoi(const char *nptr, int *flag)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	while ((*nptr >= 9 && *nptr <= 13) || *nptr == 32)
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -sign;
		nptr++;
	}
	while (*nptr && *nptr >= '0' && *nptr <= '9')
	{
		if (ft_overflow_check(result, *nptr))
		{
			*flag = 1;
			break ;
		}
		result = result * 10 + (*nptr - '0');
		nptr++;
	}
	return (result * sign);
}
