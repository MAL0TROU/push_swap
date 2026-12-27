/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oayache <oayache@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 23:25:41 by oayache           #+#    #+#             */
/*   Updated: 2026/12/26 23:25:41 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_BONUS_H
# define PARSER_BONUS_H

# include "defs.h"
# include "libft.h"
# include "gen_utils.h"
# include "stack_utils.h"

int	    ft_parse_bonus(int argc, char **argv, t_container *c);
void	ft_clear_stack(t_stack *stack);
int 	ft_init_container(t_container *c);
int     ft_to_stack(t_container *c);
int		ft_has_duplicate(int *numbers, size_t size);
int		ft_parse_int(const char *str, int *value);

#endif
