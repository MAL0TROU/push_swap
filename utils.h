/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:56:53 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/14 14:58:57 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "defs.h"

# define MAX(a, b) (a > b) ? a : b
# define MIN(a, b) (a < b) ? a : b

t_node	*ft_new_node(int value);
void    ft_lstadd_front(t_stack *stack, t_node *node);
void	ft_lstadd_back(t_stack *stack, t_node *node);
void	ft_lst_rmv(t_stack *stack, t_node *node);
void	list_printf(t_stack *stack, char *name);
void	list_print_ranks(t_stack *stack, char *name);
void	ft_lstclear(t_stack *stack);
void	ft_stack_init(t_stack *stack_a, t_ops *ops);
char	is_valid_stack(t_stack *stack);
t_stack *to_stack(char **strs);
void	free_db(void **ptr, size_t size);
int     get_nparts(char *s, char c);

#endif
