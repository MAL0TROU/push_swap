/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:25:41 by oayache           #+#    #+#             */
/*   Updated: 2026/12/27 00:24:01 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	ft_clean_up(t_container *c)
{
	if (!c)
		return (0);
	ft_lstclear(&c->a);
	ft_lstclear(&c->b);
	if (c->numbers)
		free(c->numbers);
	return (0);
}

static int	ft_clean_up_err(t_container *c)
{
	ft_clean_up(c);
	write(2, "Error\n", 6);
	return (1);
}

int	main(int argc, char **argv)
{
	t_container	c;

	if (argc < 2)
		return (0);
	ft_init_container(&c);
	if (!ft_parse_bonus(argc, argv, &c) || !ft_to_stack(&c))
		return (ft_clean_up_err(&c));
	if (ft_checker(&c.a, &c.b, NULL, 1) == 0)
		write(2, "Error\n", 6);
	else if (compute_disorder(&c.a) == 0.0 && c.b.size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	return (ft_clean_up(&c));
}
