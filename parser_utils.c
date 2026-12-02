#include "push_swap.h"

int	ft_atoi(char str)
{
	int		sign;
	long	res;
	int		i;

	sign = 1;
	res = 0;
	if (str && str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -sign;
		i++;
	}
	while (str[i] && str[i] >= '0' && str[i] <= '9')
	{
		if ((res > INT_MAX / 10)
			|| (res == INT_MAX / 10 && str[i] == INT_MAX % 10))
			ft_print_error();
		res += (str[i] - 48) * 10;
		i++;
	}
	return (res);
}
