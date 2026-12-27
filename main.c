/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/26 18:40:38 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "algos.h"

static void	sort(t_container *c)
{
	if (c->args.strategy == SIMPLE)
		simple_sort(&c->a, &c->b, &c->ops, c);
	else if (c->args.strategy == MEDIUM)
		medium_sort(&c->a, &c->b, &c->ops, &c->algo);
	else if (c->args.strategy == COMPLEX)
		complex_sort(&c->a, &c->b, &c->ops, &c->algo);
	else if (c->args.strategy == ADAPTIVE)
	{
		if (c->a.size <= 3)
			sort_small_stack(&c->a, &c->ops);
		else if (c->disorder < .2f || c->a.size <= 5)
			simple_sort(&c->a, &c->b, &c->ops, c);
		else if (c->disorder < .5f)
			medium_sort(&c->a, &c->b, &c->ops, &c->algo);
		else
			complex_sort(&c->a, &c->b, &c->ops, &c->algo);
	}
}

static int	clean_up(t_stack *a, t_stack *b, t_args *args)
{
	ft_lstclear(a);
	ft_lstclear(b);
	free(args->numbers);
	return (0);
}
static int	clean_up_err(t_stack *a, t_stack *b, t_args *args)
{
	clean_up(a, b, args);
	return (write(2, "Error\n", 6));
}

static int	setup(int argc, char **argv, t_container *c)
{
	if (!c)
		return (-1);
	ft_init(&c->a, &c->args);
	ft_init(&c->b, &c->args);
	if (!ft_parse_args(argc, argv, &c->args))
		return (-1);
	if (!ft_to_stack(&c->args, &c->a))
		return (-1);
	ft_stack_init(&c->b);
	c->ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	c->disorder = compute_disorder(&c->a);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_container	container;

	if (argc <= 1)
		return (-1);
	if (setup(argc, argv, &container) || !container.a.top)
		return (clean_up_err(&container.a, &container.b, &container.args));
	sort(&container);
	if (container.args.bench)
		make_bench(&container);
	return (clean_up(&container.a, &container.b, &container.args));
}
