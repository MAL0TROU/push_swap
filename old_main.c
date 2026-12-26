/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 17:01:02 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "algos.h"

static void	sort(t_container *c)
{
	if (c->stg == SIMPLE)
		simple_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == MEDIUM)
		medium_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == COMPLEX)
		complex_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == ADAPTIVE)
	{
		if (c->a->size <= 3)
			sort_small_stack(c->a, &c->ops);
		else if (c->disorder < .2f || c->a->size <= 10)
			simple_sort(c->a, c->b, &c->ops, &c->algo);
		else if (c->disorder < .5f)
			medium_sort(c->a, c->b, &c->ops, &c->algo);
		else
			complex_sort(c->a, c->b, &c->ops, &c->algo);
	}
}

static int	clean_up(t_stack *a, t_stack *b, char **nums, char ***args)
{
	ft_lstclear(a);
	ft_lstclear(b);
	free_db((void **)nums);
	free_tr((void ***)args);
	return (0);
}

static int	clean_up_err(t_stack *a, t_stack *b, char **nums, char ***args)
{
	clean_up(a, b, nums, args);
	return (ft_dprintf(2, "Error\n"));
}

static int	setup(char ***nums, char ***args, t_container *c)
{
	if (!args || !c)
		return (-1);
	c->stg = parse_strategy(args);
	if (c->stg == INVALID_STG)
		return (-1);
	*nums = parse_nums(args);
	if (!(*nums))
		return (-1);
	c->bench = parse_bench(args);
	if (c->bench == -1)
		return (-1);
	c->a = to_stack(*nums);
	if (!c->a || !is_valid_stack(c->a))
		return (-1);
	c->b = malloc(sizeof(t_stack));
	if (!c->b)
		return (-1);
	ft_stack_init(c->b);
	c->ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	c->disorder = compute_disorder(c->a);
	return (0);
}

int	main(int argc, char *argv[])
{
	char		**nums;
	char		***args;
	t_container	container;

	nums = NULL;
	args = NULL;
	if (argc <= 1)
		return (clean_up(NULL, NULL, NULL, NULL));
	args = split_args(argc - 1, &argv[1]);
	if (!args)
		return (clean_up_err(NULL, NULL, NULL, NULL));
	if (setup(&nums, args, &container))
		return (clean_up_err(container.a, container.b, nums, args));
	sort(&container);
	if (container.bench)
		make_bench(&container);
	return (clean_up(container.a, container.b, nums, args));
}
