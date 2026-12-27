/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:12:58 by oayache           #+#    #+#             */
/*   Updated: 2026/12/27 16:56:50 by mhmichi          ###   ########.fr       */
/*   Updated: 2026/12/26 16:30:19 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	ft_init_container(t_container *c)
{
	if (!c)
		return (0);
	c->numbers = NULL;
	c->count = 0;
	c->stg = ADAPTIVE;
	c->bench = 0;
	c->ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	c->a.top = NULL;
	c->a = (t_stack){NULL, 0};
	c->b = (t_stack){NULL, 0};
	return (1);
}

int	ft_to_stack(t_container *c)
{
	size_t	i;
	t_node	*node;

	i = 0;
	while (i < c->count)
	{
		node = ft_new_node(c->numbers[i]);
		if (!node)
			return (0);
		ft_lstadd_back(&c->a, node);
		i++;
	}
	return (1);
}

int	ft_has_duplicate(int *numbers, size_t size)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (numbers[i] == numbers[j])
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
