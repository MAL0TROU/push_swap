/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:03:20 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 14:34:49 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

int	ft_overflow_check(long num, char c, int sign)
{
	long	limit;

	limit = INT_MAX;
	if (sign < 0)
		limit = -(long)INT_MIN;
	if (num > limit / 10 || (num == limit / 10 && c - '0' > limit % 10))
		return (1);
	return (0);
}

const char	*ft_int_start(const char *str, int *sign)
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
	long		res;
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
	*value = ft_atoi(str);
	return (1);
}

void	ft_free_db(char **ptr)
{
	size_t	i;

	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
	{
		free(ptr[i]);
		i++;
	}
	free(ptr);
}

char	***ft_split_args(int argc, char **argv)
{
	char	***args;
	size_t	i;

	if (argc < 2 || !argv)
		return (NULL);
	args = malloc(sizeof(char **) * ((size_t)argc + 1));
	if (!args)
		return (NULL);
	i = 0;
	while (i < (size_t)(argc - 1))
	{
		args[i] = ft_split(argv[i + 1], ' ');
		if (!args[i])
		{
			while (i > 0)
				ft_free_db(args[--i]);
			free(args);
			return (NULL);
		}
		i++;
	}
	args[i] = NULL;
	return (args);
}
