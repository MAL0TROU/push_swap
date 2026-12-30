/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/30 15:54:18 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"

static void	sort(t_container *c)
{
	if (c->stg == SIMPLE)
		simple_sort(c);
	else if (c->stg == MEDIUM)
		medium_sort(c);
	else if (c->stg == COMPLEX)
		complex_sort(c);
	else if (c->stg == ADAPTIVE)
	{
		if (c->a.size <= 3)
			sort_small_stack(&c->a, &c->ops);
		else if (c->disorder < 0.2 || c->a.size <= 5)
			simple_sort(c);
		else if (c->disorder < 0.5)
			medium_sort(c);
		else
			complex_sort(c);
	}
}

static int	clean_up(t_container *c)
{
	if (!c)
		return (1);
	ft_lstclear(&c->a);
	ft_lstclear(&c->b);
	if (c->numbers)
		free(c->numbers);
	return (0);
}

static int	clean_up_err(t_container *c)
{
	clean_up(c);
	write(2, "Error\n", 6);
	return (1);
}

static int	setup(int argc, char **argv, t_container *c)
{
	if (!c)
		return (0);
	if (!ft_init_container(c))
		return (0);
	if (!ft_parse_args(argc, argv, c))
		return (0);
	if (!ft_to_stack(c))
		return (0);
	c->disorder = compute_disorder(&c->a);
	rank_elements(&c->a);
	return (1);
}

int	main(int argc, char *argv[])
{
	t_container	container;

	if (argc <= 1)
		return (0);
	if (!setup(argc, argv, &container) || !container.a.top)
		return (clean_up_err(&container));
	if (container.disorder == 0.0)
	{
		if (container.bench)
			make_bench(&container);
		return (clean_up(&container));
	}
	sort(&container);
	if (container.bench)
		make_bench(&container);
	return (clean_up(&container));
}
