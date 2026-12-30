/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 01:00:00 by oayache           #+#    #+#             */
/*   Updated: 2026/12/30 16:34:54 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

int	exec_op(char *op, t_stack *a, t_stack *b)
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

static int	execute(t_stack *a, t_stack *b, char **ops, int is_executed)
{
	int	i;

	i = 0;
	while (ops && ops[i] && is_executed)
		is_executed = exec_op(ops[i++], a, b);
	free_db((void **)ops);
	return (is_executed && ops);
}

int	ft_checker(t_stack *a, t_stack *b, char *joined, int is_executed)
{
	char	*ret;
	char	*temp;
	char	**splited;

	ret = get_next_line(0);
	if (!ret)
		return (-1);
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
	if (ret && ret[0] == '\n')
		free_db((void **)splited);
	free(ret);
	return (!ret && execute(a, b, splited, is_executed));
}
