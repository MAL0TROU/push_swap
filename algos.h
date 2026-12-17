/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algos.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:03:38 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 18:08:04 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ALGOS_H
# define ALGOS_H

# include "defs.h"
# include "gen_utils.h"

void	simple_sort(t_stack *a, t_stack *b, t_ops *ops, t_algo *algo);
void	medium_sort(t_stack *a, t_stack *b, t_ops *ops, t_algo *algo);
void	complex_sort(t_stack *a, t_stack *b, t_ops *ops, t_algo *algo);

#endif
