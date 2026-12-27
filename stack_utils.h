/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 11:43:22 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/27 11:49:22 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_UTILS_H

# include "gen_utils.h"

void	sort_small_stack(t_stack *s, t_ops *ops);
void	rank_elements(t_stack *s);
void	ft_stack_init(t_stack *s);
void	ft_lstclear(t_stack *stack);
void	ft_lst_rmv(t_stack *stack, t_node *node);
void	ft_lstadd_front(t_stack *stack, t_node *node);
void	ft_lstadd_back(t_stack *stack, t_node *node);
t_node	*ft_new_node(int value);

#endif