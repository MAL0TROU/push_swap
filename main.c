/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/17 13:25:40 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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
	char	**args;
	size_t	args_count;
	t_strategy	stg;
	t_algo		algo;
	int	bench;
	double	disorder;

	bench = 0;
	stg = ADAPTIVE;
	args_count = 0;
	if (argc <= 1)
		return (ft_put_error("Error\n"));
	args = parse(&argv[1], argc - 1, &stg, &args_count);
	if (!args)
		return (ft_put_error("Error\n"));
	bench = get_bench_status(&argv[1], argc - 1);
	a = to_stack(args);
	if (!a || !is_valid_stack(a))
	{
		free_db(args, args_count);
		return (ft_put_error("Error\n"));
	}
	b = malloc(sizeof(t_stack));
	if (!b)
	{
		ft_lstclear(a);
		free(a);
		free_db(args, args_count);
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
	free(a);
	ft_lstclear(b);
	free(b);
	free_db(args, args_count);
	return (0);
}
