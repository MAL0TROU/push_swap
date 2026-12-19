/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:40:18 by oayache           #+#    #+#             */
/*   Updated: 2026/12/17 14:05:14 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"

int	is_sorted(t_stack *a)
{
	int i = 0;
	t_node	*curr;
	if (a->size < 2)
		return 1;
	curr = a->top;
	while (i < a->size)
	{
		if (curr->val < curr->next->val)
		{
			i++;
			curr = curr->next;
			if (curr == a->top->prev)
				return (1);
		}
		else
			return (0);
	}
	return (1);
}

void	ft_checker(t_stack *a, t_stack *b, t_ops *ops)
{
	int	i = 0;
	char	*joined = NULL;
	char	*ret;
	ret = get_next_line(0);
	while (ret)
	{
		joined = ft_strjoin(joined, ret);
		free(ret);
		ret = get_next_line(0);
	}
	char **splited = ft_split(joined, '\n');
	while (splited[i])
	{
		if (!ft_strncmp("pa", splited[i], 3))
			pa(a, b, ops);
		else if (!ft_strncmp("pb", splited[i], 3))
			pb(b, a, ops);
		else if (!ft_strncmp("ra", splited[i], 3))
			ra(a, ops);
		else if (!ft_strncmp("rb", splited[i], 3))
			rb(b, ops);
		else if (!ft_strncmp("rr", splited[i], 3))
			rr(a, b, ops);
		else if (!ft_strncmp("rra", splited[i], 4))
			rra(a, ops);
		else if (!ft_strncmp("rrb", splited[i], 4))
			rrb(b, ops);
		else if (!ft_strncmp("rrr", splited[i], 4))
			rrr(a, b, ops);
		else if (!ft_strncmp("sa", splited[i], 3))
			sa(a, ops);
		else if (!ft_strncmp("sb", splited[i], 3))
			sb(b, ops);
		else if (!ft_strncmp("ss", splited[i], 3))
			ss(a, b, ops);
		else
		{
			write(1, "ERROR\n", 7);
			free(splited[i]);
			free(splited);
			return ;
		}
		free(splited[i]);
		i++;
	}
	free(splited);
	if (is_sorted(a))
		printf("OK\n");
	else
		printf("KO\n");
}

int	main(int argc, char *argv[])
{
	t_stack a;
	t_stack b;
	t_stack	*c;
	t_ops ops;
	t_strategy stg;
	stg = ADAPTIVE;
	size_t args_count = 0;
	ft_stack_init(&b, &ops);
	c = to_stack(parse(&argv[1], argc - 1, &stg, &args_count));
	if (!is_valid_stack(c))
		return 1;
	ft_checker(c, &b, &ops);
	ft_lstclear(c);
}
