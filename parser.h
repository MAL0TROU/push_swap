/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:04:39 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/27 16:18:05 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "defs.h"
# include "libft.h"
# include "gen_utils.h"
# include "stack_utils.h"

int	ft_parse_args(int argc, char **argv, t_container *c);
int	ft_init_container(t_container *c);
int	ft_to_stack(t_container *c);
int	ft_has_duplicate(int *numbers, size_t size);
int	ft_parse_int(const char *str, int *value);

#endif
