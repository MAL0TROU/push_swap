#include "push_swap.h"
#include "libft.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}
void	ft_init(t_args *args)
{
	if (!args)
		return ;
	args->numbers = NULL;
	args->count = 0;
	args->strategy = ADAPTIVE;
	args->strategy_set = 0;
	args->bench = 0;
}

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

static void	ft_free_db(char **ptr);

static char	***ft_split_args(int argc, char **argv)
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

static void	ft_free_db(char **ptr)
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

static void	ft_free_split_args(char ***ptr)
{
	size_t	i;

	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
	{
		ft_free_db(ptr[i]);
		i++;
	}
	free(ptr);
}

int	ft_strategy_extractor(const char *str, t_args *args)
{
	int			tmp;

	if (ft_strcmp(str, "--bench") == 0)
		args->bench = 1;
	else if (ft_strcmp(str, "--simple") == 0)
	{
		args->strategy = SIMPLE;
		args->strategy_set = 1;
	}
	else if (ft_strcmp(str, "--complex") == 0)
	{
		args->strategy = COMPLEX;
		args->strategy_set = 1;
	}
	else if (ft_strcmp(str, "--medium") == 0)
	{
		args->strategy = MEDIUM;
		args->strategy_set = 1;
	}
	else if (ft_parse_int(str, &tmp))
		args->count++;
	else
		return (0);
	return (1);
}
static int	ft_validate_args(char ***splited, t_args *args)
{
	int	i;
	int	j;

	i = 0;
	while (splited[i])
	{
		j = 0;
		while (splited[i][j])
		{
			if (ft_strategy_extractor(splited[i][j], args) == 0)
			{
				ft_free_split_args(splited);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

/* Fills the number array, then rejects values duplicated earlier in it. */
int	ft_fill_validate(char ***splited, t_args *args)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = 0;
	k = 0;
	while (splited[i])
	{
		j = 0;
		while (splited[i][j])
		{
			if (ft_parse_int(splited[i][j], &args->numbers[k]))
				k++;
			j++;
		}
		i++;
	}
	i = 0;
	while (i < args->count)
	{
		j = 0;
		while (j < i)
		{
			if (args->numbers[i] == args->numbers[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	ft_parse_args(int argc, char **argv, t_args *args)
{
	char	***splited;

	if (argc < 2)
		return (1);
	splited = ft_split_args(argc, argv);
	if (!splited)
		return (0);
	if (!ft_validate_args(splited, args))
		return (0);
	if (args->count > 0)
	{
		args->numbers = malloc(sizeof(int) * args->count);
		if (!args->numbers)
		{
			ft_free_split_args(splited);
			return (0);
		}
	}
	if (!ft_fill_validate(splited, args))
	{
		ft_free_split_args(splited);
		return (0);
	}
	ft_free_split_args(splited);
	return (1);
}
