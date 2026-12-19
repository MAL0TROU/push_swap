/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 15:14:14 by oayache          ###   ########.fr       */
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

static char	***split_args(int argc, char **argv)
{
	char	***args;
	size_t	i;

	args = (char ***)malloc(sizeof(char **) * (size_t)argc + 1);
	if (!args)
		return (NULL);
	i = 0;
	while (i < argc)
	{
		args[i] = ft_split(argv[i], SPACE);
		if (!args[i])
		{
			while (i)
				free_db((void **)args[--i]);
			free((void ***)args);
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

void	sort(t_strategy stg, t_stack *a, t_stack *b, t_ops *ops, t_algo *algo)
{
	double	disorder;

	disorder = compute_disorder(a);
	if (a->size <= 3)
		sort_small_stack(a, ops);
	else if (stg == SIMPLE)
		simple_sort(a, b, ops, algo);
	else if (stg == MEDIUM)
		medium_sort(a, b, ops, algo);
	else if (stg == COMPLEX)
		complex_sort(a, b, ops, algo);
	else if (stg == ADAPTIVE)
	{
		if (disorder < .2f)
			simple_sort(a, b, ops, algo);
		else if (disorder < .5f)
			medium_sort(a, b, ops, algo);
		else
			complex_sort(a, b, ops, algo);
	}
}

void	clean_up(t_stack *a, t_stack *b, char **nums, char ***args)
{
	ft_lstclear(a);
	ft_lstclear(b);
	free_db((void **)nums);
	free_tr((void ***)args);
}

int	clean_up_err(t_stack *a, t_stack *b, char **nums, char ***args)
{
	clean_up(a, b, nums, args);
	return (ft_dprintf(2, "Error\n"));
}

int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;
	t_ops	ops;
	char	**nums;
	char	***args;
	t_strategy	stg;
	t_algo		algo;
	int	bench;
	double	disorder;

	a = NULL;
	b = NULL;
	nums = NULL;
	args = NULL;
	bench = 0;
	stg = ADAPTIVE;
	if (argc <= 1)
		return (clean_up_err(a, b, nums, args));
	args = split_args(argc - 1, &argv[1]);
	if (!args)
		return (clean_up_err(a, b, nums, args));
	stg = parse_strategy(args);
	if (stg == INVALID_STG)
		return (clean_up_err(a, b, nums, args));
	nums = parse_nums(args);
	if (!nums)
		return (clean_up_err(a, b, nums, args));
	bench = parse_bench(args);
	if (bench == -1)
		return (clean_up_err(a, b, nums, args));
	a = to_stack(nums);
	if (!a || !is_valid_stack(a))
		return (clean_up_err(a, b, nums, args));
	b = malloc(sizeof(t_stack));
	if (!b)
		return (clean_up_err(a, b, nums, args));
	ft_stack_init(b, &ops);
	disorder = compute_disorder(a);
	sort(stg, a, b, &ops, &algo);
	if (bench)
		make_bench(disorder, stg, ops, algo);
	clean_up(a, b, nums, args);
	return (0);
}
