/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:52:40 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 17:10:12 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

void	free_tr(void ***ptr)
{
	size_t	i;
	
	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
		free_db(ptr[i++]);
	free_db(ptr[i]);
	free(ptr);
}

void	free_db(void **ptr)
{
	size_t	i;

	if (!ptr)
		return ;
	i = 0;
	while (ptr[i])
		free(ptr[i++]);
	free(ptr);
}

int	get_nparts(char *s, char c)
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

double	compute_disorder(t_stack *a)
{
	int		mistakes;
	int		total_pairs;
	t_node	*curr_i;
	t_node	*curr_j;

	mistakes = 0;
	total_pairs = 0;
	curr_i = a->top;
	while (a->size > 0  && curr_i->next != a->top)
	{
		curr_j = curr_i->next;
		while (curr_j != a->top)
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
			free_tr((void ***)args);
			return (NULL);
		}
		i++;
	}
	args[i] = NULL;
	return (args);
}