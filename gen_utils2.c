/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:10:10 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:04:00 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

double	compute_disorder(t_stack *a)
{
	int		mistakes;
	int		total_pairs;
	t_node	*curr_i;
	t_node	*curr_j;

	mistakes = 0;
	total_pairs = 0;
	curr_i = a->top;
	while (curr_i->next != a->top)
	{
		curr_j = curr_i->next;
		while (curr_j->next != a->top)
		{
			total_pairs++;
			if (curr_i->val > curr_j->val)
				mistakes++;
			curr_j = curr_j->next;
		}
		curr_i = curr_i->next;
	}
	return ((double)mistakes / total_pairs);
}

size_t	ft_sqrt(size_t n)
{
	size_t	i;

	i = 0;
	while (i * i < n && i < n / 2)
		i++;
	return (i);
}

char	***split_args(int argc, char **argv)
{
	char	***args;
	size_t	i;

	args = (char ***)malloc(sizeof(char **) * ((size_t)argc + 1));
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
