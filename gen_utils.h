/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:56:53 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:53:06 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GEN_UTILS_H
# define GEN_UTILS_H

# include "defs.h"
# include "ft_math.h"

t_node	*ft_new_node(int value);
void	ft_lstadd_front(t_stack *stack, t_node *node);
void	ft_lstadd_back(t_stack *stack, t_node *node);
void	ft_lst_rmv(t_stack *stack, t_node *node);
void	list_printf(t_stack *stack, char *name);
void	list_print_ranks(t_stack *stack, char *name);
void	ft_lstclear(t_stack *stack);
void	ft_stack_init(t_stack *s);
char	is_valid_stack(t_stack *stack);
t_stack	*to_stack(char **strs);
void	free_tr(void ***ptr);
void	free_db(void **ptr);
int		get_nparts(char *s, char c);
int		ft_isflag(char *str);
char	ft_isnum(char *s);
int		ft_atoi(const char *nptr, int *flag);
int		ft_isdigit(int c);
char	**ft_split(char const *s, char c);
char	*ft_strdup(const char *s);
size_t	ft_strlen(const char *s);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	ft_sqrt(size_t n);
void	sort_small_stack(t_stack *s, t_ops *ops);
int		convert_to_stack(char **strs, t_stack *stack, size_t size);
int		convert_to_int(char **strs, size_t i, t_stack *stack);
void	rank_elements(t_stack *s);
double	compute_disorder(t_stack *a);
char	***split_args(int argc, char **argv);

#endif
