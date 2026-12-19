/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils3.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:27:44 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/18 14:58:45 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"
#include "push_swap.h"

void	sort_small_stack(t_stack *s, t_ops *ops)
{
	size_t	min;
	size_t	max;

	min = 0;
	max = 0;
	if (s->top->next->val > s->top->val || s->top->prev->val > s->top->val)
	{
		if (s->top->next->val > s->top->prev->val)
			max = 1;
		else
			max = 2;
	}
	if (s->top->next->val < s->top->val || s->top->prev->val < s->top->val)
	{
		if (s->top->next->val < s->top->prev->val)
			min = 1;
		else
			min = 2;
	}
	if (max == 0)
		ra(s, ops);
	else if (max == 1)
		rra(s, ops);
	if (max == 2 && min == 1 || max == 1 && min == 0 || max == 0 && min == 2)
		sa(s, ops);
}

void	list_print_ranks(t_stack *stack, char *name)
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
		printf("%d ", current->rank);
		current = current->next;
		if (current == stack->top)
			break ;
	}
	printf("\n");
}

int	convert_to_int(char **strs, size_t i, t_stack *stack)
{
	int		flag;
	t_node	*node;

	flag = 0;
	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->val = ft_atoi(strs[i], &flag);
	if (flag)
	{
		free(node);
		return (0);
	}
	node->rank = 0;
	ft_lstadd_back(stack, node);
	return (1);
}

int	convert_to_stack(char **strs, t_stack *stack, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size - 1 && strs[i])
	{
		if (!ft_isnum(strs[i]))
		{
			ft_lstclear(stack);
			return (0);
		}
		if (!convert_to_int(strs, i, stack))
			return (0);
		i++;
	}
	if (!convert_to_int(strs, i, stack))
		return (0);
	return (1);
}

void	rank_elements(t_stack *s)
{
	size_t	count;
	size_t	i;
	t_node	*curr_i;
	t_node	*curr_j;

	curr_i = s->top;
	i = 0;
	while (curr_i && i < s->size)
	{
		count = 0;
		curr_j = curr_i->next;
		while (curr_j && curr_j != curr_i)
		{
			if (curr_j->val < curr_i->val)
				count++;
			curr_j = curr_j->next;
		}
		curr_i->rank = count;
		curr_i = curr_i->next;
		i++;
	}
}
