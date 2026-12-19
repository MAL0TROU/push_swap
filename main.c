/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/18 21:20:51 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "algos.h"

static void	ft_print_stack_top(t_stack *stack)
{
	if (!stack)
		return ;
	if (!stack->top)
		return ;
	printf("Top -> %d\n", stack->top->val);
}

static int	ft_put_error(char *err)
{
	if (!err)
		return (-1);
	write(2, err, ft_strlen(err));
	return (-1);
}

static char	***split_args(int argc, char **argv)
{
	char	***args;
	size_t	i;

	args = (char ***)ft_calloc(sizeof(char **), (size_t)argc + 1);
	if (!args)
		return (NULL);
	i = 0;
	while (i < argc)
	{
		args[i] = ft_split(argv[i], SPACE);
		if (!args[i])
		{
			free_db(args[i], get_nparts(argv[i], SPACE));
			return (NULL);
		}
		i++;
	}
	args[i] = NULL;
	return (args);
}

void	print_ops(t_ops *ops)
{
	size_t	total;

	total = ops->sa + ops->sb + ops->pb + ops->pa + ops->ra + ops->rra + ops->rb + ops->rrb;
	printf("Total operations: %zu\n", total);
}

int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;
	t_ops	ops;
	char	**nums;
	char	***args;
	size_t	nums_count;
	t_strategy	stg;
	t_algo		algo;
	int	bench;
	double	disorder;

	bench = 0;
	stg = ADAPTIVE;
	nums_count = 0;
	if (argc <= 1)
		return (ft_put_error("Error\n"));
	args = split_args(argc - 1, &argv[1]);
	if (!args)
		return (ft_put_error("Error\n"));
	stg = parse_strategy(args);
	if (stg == INVALID_STG)
	{
		free_tr(args, argc - 1);
		return (ft_put_error("Error\n"));
	}
	nums = parse_nums(args, &nums_count);
	if (!nums)
	{
		free_tr(args, argc - 1);
		return (ft_put_error("Error\n"));
	}
	bench = parse_bench(args);
	a = to_stack(nums);
	if (!a || !is_valid_stack(a))
	{
		ft_lstclear(a);
		free_tr(args, argc - 1);
		free_db(nums, nums_count);
		return (ft_put_error("Error\n"));
	}
	b = malloc(sizeof(t_stack));
	if (!b)
	{
		ft_lstclear(a);
		free_tr(args, argc - 1);
		free_db(nums, nums_count);
		return (ft_put_error("Error\n"));
	}
	ft_stack_init(b, &ops);
	disorder = compute_disorder(a);
	if (a->size <= 3)
		sort_small_stack(a, &ops);
	else if (stg == SIMPLE)
		simple_sort(a, b, &ops, &algo);
	else if (stg == MEDIUM)
		medium_sort(a, b, &ops, &algo);
	else if (stg == COMPLEX)
		complex_sort(a, b, &ops, &algo);
	else if (stg == ADAPTIVE)
	{
		if (disorder < .2f)
			simple_sort(a, b, &ops, &algo);
		else if (disorder < .5f)
			medium_sort(a, b, &ops, &algo);
		else
			complex_sort(a, b, &ops, &algo);
	}
	if (bench)
		make_bench(disorder, stg, ops, algo);
	ft_lstclear(a);
	ft_lstclear(b);
	free_db(nums, nums_count);
	free_tr(args, argc - 1);
	return (0);
}
