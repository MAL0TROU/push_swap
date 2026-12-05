/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algos.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:03:38 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/05 12:56:59 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ALGOS_H
# define ALGOS_H

# include "../push_swap.h"

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops);
void	medium_sort(t_stack *a, t_stack *b, t_ops *ops);
void	complex_sort(t_stack *a, t_stack *b, t_ops *ops);
void	adaptive_sort(t_stack *a, t_stack *b, t_ops *ops);

#endif
