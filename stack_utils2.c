#include "utils.h"

void	ft_lstclear(t_stack *stack)
{
	t_node	*current;

	if (!stack->top)
		return ;
	while (stack->top)
	{
		current = stack->top;
		ft_lst_rmv(stack, current);
		free(current);
	}
}

void	ft_stack_init(t_stack *stack_a, t_ops *ops)
{
	stack_a->top = NULL;
	stack_a->size = 0;
	*ops = (t_ops){0, 0, 0, 0, 0, 0, 0, 0, 0};
}

char	is_valid_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*s;

	if (!stack)
		return (0);
	if (!stack->top)
		return (0);
	current = stack->top;
	while (current->next != stack->top)
	{
		s = current->next;
		while (s->next != current)
		{
			if (s->val == current->val)
				return (0);
			s = s->next;
		}
		if (s->val == current->val)
			return (0);
		current = current->next;
	}
	return (1);
}

t_stack	*to_stack(char **strs)
{
	t_stack	*stack;
	size_t	i;
	size_t	size;
	t_node	*node;

	if (!strs)
		return (NULL);
	i = 0;
	while (strs[i])
		i++;
	stack = malloc(sizeof(t_stack));
	if (!stack)
		return (NULL);
	size = i;
	stack->top = NULL;
	node = NULL;
	i = 0;
	while (i < size - 1 && strs[i])
	{
		if (!ft_isnum(strs[i]))
		{
			ft_lstclear(stack);
			return (NULL);
		}
		node = malloc(sizeof(t_node));
		if (!node)
		{
			ft_lstclear(stack);
			return (NULL);
		}
		node->val = ft_atoi(strs[i]);
		node->rank = 0;
		ft_lstadd_back(stack, node);
		i++;
	}
	node = malloc(sizeof(t_node));
	if (!node)
	{
		ft_lstclear(stack);
		return (NULL);
	}
	node->val = ft_atoi(strs[i]);
	node->rank = 0;
	ft_lstadd_back(stack, node);
	return (stack);
}