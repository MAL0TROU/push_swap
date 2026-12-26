/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 14:12:58 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 16:30:19 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "push_swap.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && *s1 == *s2)
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

void	ft_init(t_stack *stack, t_args *args)
{
	if (!args || !stack)
		return ;
	args->numbers = NULL;
	args->count = 0;
	args->strategy = ADAPTIVE;
	args->bench = 0;
	stack->top = NULL;
	stack->size = 0;
}

void	*ft_to_stack(t_args *args, t_stack *stack)
{
	size_t	i;
	t_node	*node;

	i = 0;
	while (i < args->count)
	{
		node = ft_new_node(args->numbers[i]);
		if (!node)
			return (NULL);
		ft_lstadd_back(stack, node);
		i++;
	}
	return (stack);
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
