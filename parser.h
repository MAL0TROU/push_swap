/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:56:04 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 15:16:09 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "gen_utils.h"

char		**parse_nums(char ***args);
t_strategy	parse_strategy(char ***args);
int			parse_bench(char ***args);
int			is_bench(char *arg);

#endif
