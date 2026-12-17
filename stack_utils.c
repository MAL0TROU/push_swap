/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:28:45 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 12:33:47 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

t_node	*ft_new_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->val = value;
	node->prev = NULL;
	node->next = NULL;
	return (node);
}

void	ft_lstadd_front(t_stack *stack, t_node *node)
{
	t_node	*bottom;

	if (!stack || !node)
		return ;
	if (!stack->top)
	{
		stack->top = node;
		node->prev = node;
		node->next = node;
		stack->size++;
		return ;
	}
	bottom = stack->top->prev;
	node->next = stack->top;
	node->prev = stack->top->prev;
	stack->top->prev = node;
	bottom->next = node;
	stack->top = node;
	stack->size++;
}

void	ft_lstadd_back(t_stack *stack, t_node *node)
{
	if (!stack || !node)
		return ;
	if (!stack->top)
	{
		stack->top = node;
		node->prev = node;
		node->next = node;
		stack->size++;
		return ;
	}
	node->prev = stack->top->prev;
	node->next = stack->top;
	stack->top->prev->next = node;
	stack->top->prev = node;
	stack->size++;
}

void	ft_lst_rmv(t_stack *stack, t_node *node)
{
	if (!stack || !node || !stack->top)
		return ;
	if (stack->size == 1)
	{
		stack->top = NULL;
		node->prev = NULL;
		node->next = NULL;
		stack->size--;
		return ;
	}
	stack->size--;
	if (node == stack->top)
	{
		stack->top = node->next;
		stack->top->prev = node->prev;
		node->prev->next = stack->top;
		node->prev = NULL;
		node->next = NULL;
		return ;
	}
	node->prev->next = node->next;
	node->next->prev = node->prev;
	node->prev = NULL;
	node->next = NULL;
}

void	list_printf(t_stack *stack, char *name)
{
	t_node	*current;

	printf("%s: ", name);
	if (!stack || !stack->top || !stack->size)
	{
		printf("\n");
		return ;
	}
	current = stack->top;
	while (1)
	{
		printf("%d ", current->val);
		current = current->next;
		if (current == stack->top)
			break ;
	}
	printf("\n");
}
