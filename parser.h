/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 16:04:39 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/26 17:53:25 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H

# include "libft.h"
# include "gen_utils.h"

int	ft_parse_args(int argc, char **argv, t_args *args);
void	ft_init(t_stack *stack, t_args *args);
void	*ft_to_stack(t_args *args, t_stack *stack);
int	ft_has_duplicate(int *numbers, size_t size);
int	ft_parse_int(const char *str, int *value);

#endif
