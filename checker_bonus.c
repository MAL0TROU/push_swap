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

static int	is_sorted(t_stack *a, t_stack *b)
{
	size_t	i;
	t_node	*cur;

	if (b->size != 0)
		return (0);
	if (a->size < 2)
		return (1);
	i = 0;
	cur = a->top;
	while (i < a->size - 1)
	{
		if (cur->val >= cur->next->val)
			return (0);
		cur = cur->next;
		i++;
	}
	return (1);
}

static int	exec_op(char *op, t_stack *a, t_stack *b)
{
	if (!ft_strcmp(op, "sa"))
		sa(a);
	else if (!ft_strcmp(op, "sb"))
		sb(b);
	else if (!ft_strcmp(op, "ss"))
		ss(a, b);
	else if (!ft_strcmp(op, "pa"))
		pa(a, b);
	else if (!ft_strcmp(op, "pb"))
		pb(b, a);
	else if (!ft_strcmp(op, "ra"))
		ra(a);
	else if (!ft_strcmp(op, "rb"))
		rb(b);
	else if (!ft_strcmp(op, "rr"))
		rr(a, b);
	else if (!ft_strcmp(op, "rra"))
		rra(a);
	else if (!ft_strcmp(op, "rrb"))
		rrb(b);
	else if (!ft_strcmp(op, "rrr"))
		rrr(a, b);
	else
		return (0);
	return (1);
}

static int	ft_checker(t_stack *a, t_stack *b, char *joined, int is_executed)
{
	char	*ret;
	char	*temp;
	char	**splited;
	int		i;

	ret = get_next_line(0);
	while (ret && ret[0] != '\n' && ft_strchr(ret, '\n'))
	{
		temp = ft_strjoin(joined, ret);
		free(joined);
		free(ret);
		if (!temp)
			return (0);
		joined = temp;
		ret = get_next_line(0);
	}
	splited = ft_split(joined, '\n');
	free(joined);
	free(ret);
	i = 0;
	while (!ret && splited && splited[i] && is_executed)
		is_executed = exec_op(splited[i++], a, b);
	free_db((void **)splited);
	return (!ret && is_executed);
}

int	main(int argc, char **argv)
{
	t_stack	a;
	t_stack	b;
	t_args	args;

	if (argc < 2)
		return (0);
	ft_init(&a, &args);
	b = (t_stack){NULL, 0};
	if (!ft_parse_bonus(argc, argv, &args) || !ft_to_stack(&args, &a)
		|| !ft_checker(&a, &b, NULL, 1))
		write(2, "Error\n", 6);
	else if (is_sorted(&a, &b))
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	ft_clear_stack(&a);
	ft_clear_stack(&b);
	free(args.numbers);
	return (0);
}
