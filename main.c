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

void	sort(t_container *c)
{
	if (c->a->size <= 3)
		sort_small_stack(c->a, &c->ops);
	else if (c->stg == SIMPLE)
		simple_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == MEDIUM)
		medium_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == COMPLEX)
		complex_sort(c->a, c->b, &c->ops, &c->algo);
	else if (c->stg == ADAPTIVE)
	{
		if (c->disorder < .2f || c->a->size <= 10)
			simple_sort(c->a, c->b, &c->ops, &c->algo);
		else if (c->disorder < .5f)
			medium_sort(c->a, c->b, &c->ops, &c->algo);
		else
			complex_sort(c->a, c->b, &c->ops, &c->algo);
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
	char	**nums;
	char	***args;
	t_container	container;

	nums = NULL;
	args = NULL;
	if (argc <= 1)
		return (clean_up_err(NULL, NULL, NULL, NULL));
	args = split_args(argc - 1, &argv[1]);
	if (!args)
		return (clean_up_err(NULL, NULL, NULL, NULL));
	container.stg = parse_strategy(args);
	if (container.stg == INVALID_STG)
		return (clean_up_err(NULL, NULL, NULL, args));
	nums = parse_nums(args);
	if (!nums)
		return (clean_up_err(NULL, NULL, NULL, args));
	container.bench = parse_bench(args);
	if (container.bench == -1)
		return (clean_up_err(NULL, NULL, nums, args));
	container.a = to_stack(nums);
	if (!container.a || !is_valid_stack(container.a))
		return (clean_up_err(container.a, NULL, nums, args));
	container.b = malloc(sizeof(t_stack));
	if (!container.b)
		return (clean_up_err(container.a, NULL, nums, args));
	ft_stack_init(container.b);
	container.ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	container.disorder = compute_disorder(container.a);
	sort(&container);
	if (container.bench)
		make_bench(&container);
	clean_up(container.a, container.b, nums, args);
	return (0);
}
