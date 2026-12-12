/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:29:26 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/12 11:47:52 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_print_stack_top(t_stack *stack)
{
	if (!stack)
		return ;
	if (!stack->top)
		return ;
	printf("Top -> %d\n", stack->top->val);
}

static int	ft_put_error(char *err)
{
	if (!err)
		return (-1);
	write(2, err, ft_strlen(err));
	return (-1);
}

static int	get_nparts(char *s, char c)
{
	size_t	i;
	int		nparts;

	i = 0;
	nparts = 1;
	if (!s)
		return (0);
	while (s[i] == c && s[i])
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (i < ft_strlen(s) - 1)
			if (s[i] == c && s[i + 1] != c)
				nparts++;
		i++;
	}
	return (nparts);
}

static void	free_db(void **ptr, size_t size)
{
	while (size > 0)
		free(ptr[--size]);
	free(ptr);
}

char	ft_isnum(char *s)
{
	while (*s)
	{
		if (*s == '-')
			s++;
		if (!*s || !ft_isdigit(*s))
			return (0);
		s++;
	}
	return (1);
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

void	print_ops(t_ops *ops)
{
	size_t	total;

	total = ops->sa + ops->sb + ops->pb + ops->pa + ops->ra + ops->rra + ops->rb + ops->rrb;
	printf("Total operations: %zu\n", total);
}

t_strategy	extract_strategy(char *arg)
{
	if (!arg)
		return (INVALID_STG);
	if (ft_strncmp(arg, SIMP_ARG, MAX(ft_strlen(arg), ft_strlen(SIMP_ARG))) == 0)
		return (SIMPLE);
	else if (ft_strncmp(arg, MEDI_ARG, MAX(ft_strlen(arg), ft_strlen(MEDI_ARG))) == 0)
		return (MEDIUM);
	else if (ft_strncmp(arg, COMP_ARG, MAX(ft_strlen(arg), ft_strlen(COMP_ARG))) == 0)
		return (COMPLEX);
	else if (ft_strncmp(arg, ADAP_ARG, MAX(ft_strlen(arg), ft_strlen(ADAP_ARG))) == 0)
		return (ADAPTIVE);
	return (INVALID_STG);
}

char	**parse(char **argv, int count, t_strategy *stg, int *size, int *bench)
{
	char	**strs;
	char	**parts;
	size_t	i;
	size_t	j;
	t_strategy	old_stg;

	if (!argv || count <= 0)
		return (NULL);
	i = 0;
	*size = 0;
	while (i < count)
		*size += get_nparts(argv[i++], SPACE);
	i = 0;
	j = 0;
	old_stg = *stg;
	while (i < *size)
	{
		if (ft_strncmp(argv[i], "--", MIN(ft_strlen(argv[i]), 2)) != 0)
		{
			i++;
			continue ;
		}
		if (ft_strncmp(argv[i], BENCH_ARG, MAX(ft_strlen(argv[i]), ft_strlen(BENCH_ARG))) == 0)
		{
			if (*bench)
				return (NULL);
			*bench = 1;
			i++;
			continue ;
		}
		*stg = extract_strategy(argv[i++]);
		if (j > 0 && old_stg != *stg)
			*stg = INVALID_STG;
		if (*stg == INVALID_STG)
			return (NULL);
		old_stg = *stg;
		j++;
	}
	(*size) -= j;
	strs = (char **)malloc(sizeof(char *) * (*size + 1));
	if (!strs)
		return (NULL);
	*size = 0;
	i = 0;
	while (i < count)
	{
		parts = ft_split(argv[i], SPACE);
		if (!parts)
		{
			free_db(strs, *size);
			return (NULL);
		}
		j = 0;
		while (parts[j])
		{
			if (!ft_isnum(parts[j]))
			{
				j++;
				continue ;
			}
			strs[*size] = ft_strdup(parts[j]);
			if (!strs[*size])
			{
				free_db(parts, get_nparts(argv[i], SPACE));
				free_db(strs, *size);
				return (NULL);
			}
			j++;
			(*size)++;
		}
		free_db((void **)parts, j);
		i++;
	}
	strs[*size] = NULL;
	return (strs);
}

int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;
	t_ops	ops;
	char	**args;
	size_t	args_count;
	t_strategy	stg;
	int	bench;

	bench = 0;
	stg = ADAPTIVE;
	args_count = 0;
	if (argc <= 1)
		return (ft_put_error("Error\n"));
	args = parse(&argv[1], argc - 1, &stg, &args_count, &bench);
	if (!args)
		return (ft_put_error("Error\n"));
	a = to_stack(args);
	if (!a || !is_valid_stack(a))
	{
		free_db(args, args_count);
		return (ft_put_error("Error\n"));
	}
	b = malloc(sizeof(t_stack));
	if (!b)
	{
		ft_lstclear(a);
		free(a);
		free_db(args, args_count);
		return (ft_put_error("Error\n"));
	}
	ft_stack_init(b, &ops);
	if (bench)
		printf("bench enabled.\n");
	//list_printf(a, "a");
	//list_printf(b, "b");
	if (stg == SIMPLE)
	{
		printf("simple sort %d:\n", stg);
		simple_sort(a, b, &ops);
		print_ops(&ops);
	}
	else if (stg == MEDIUM)
	{
		printf("medium sort %d:\n", stg);
		medium_sort(a, b, &ops);
		print_ops(&ops);
	}
	else if (stg == COMPLEX)
	{
		//printf("complex sort %d:\n", stg);
		complex_sort(a, b, &ops);
		//print_ops(&ops);
	}
	else if (stg == ADAPTIVE)
		printf("adaptive sort %d:\n", stg);
	//list_printf(a, "a");
	//list_printf(b, "b");
	ft_lstclear(a);
	free(a);
	ft_lstclear(b);
	free(b);
	free_db(args, args_count);
	return (0);
}
