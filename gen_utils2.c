/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 17:10:10 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 17:19:08 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gen_utils.h"

double	compute_disorder(t_stack *a)
{
	int	mistakes;
	int	total_pairs;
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
	return ((double)mistakes/total_pairs);
}
