/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:56:04 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/12 16:34:48 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

int	get_strategy(char **argv, int size, t_strategy *stg, int *bench);
char	**parse(char **argv, int count, size_t size);
char	**parse_handler(char **argv, int count, t_strategy *stg, int *size, int *bench);

#endif
