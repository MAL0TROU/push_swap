/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 10:40:18 by oayache           #+#    #+#             */
/*   Updated: 2026/12/19 16:25:03 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "get_next_line.h"
#include "gen_utils.h"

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
	char	*temp;
	char	*joined = NULL;
	char	*ret;
	ret = get_next_line(0);
	while (ret)
	{
		temp = ft_strjoin(joined, ret);
		if (!temp)
		{
			free(joined);
			free(ret);
			return ;
		}
		free(joined);
		joined = temp;
		free(ret);
		ret = get_next_line(0);
	}
	char **splited = ft_split(joined, '\n');
	free(joined);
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
	t_stack *a;
	t_stack *b;
	t_ops ops;
	char ***args;
	t_strategy stg;
	stg = ADAPTIVE;
	size_t args_count = 0;
	args = split_args(argc - 1, &argv[1]);
	if (!args)
		return (1);
	b = (t_stack *)malloc(sizeof(t_stack));
	if (!b)
	{
		free_tr((void ***)args);
		return (1);
	}
	ft_stack_init(b, &ops);
	char **nums = parse_nums(args);
	if (!nums)
	{
		free_tr((void ***)args);
		return (1);
	}
	a = to_stack(nums);
	if (!a || !is_valid_stack(a))
	{
		ft_lstclear(a);
		ft_lstclear(b);
		free_db((void **)nums);
		free_tr((void ***)args);
		return (1);
	}
	ft_checker(a, b, &ops);
	ft_lstclear(a);
	ft_lstclear(b);
	free_db((void **)nums);
	free_tr((void ***)args);
}
