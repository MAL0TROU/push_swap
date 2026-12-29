/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 00:00:00 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/29 01:30:00 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef OPS_H
# define OPS_H

# include "stack_utils.h"

int	rrotate(t_stack *stack, t_ops *ops);
int	rotate(t_stack *stack, t_ops *ops);
int	swap(t_stack *stack, t_ops *ops);
int	push(t_stack *stack_a, t_stack *stack_b, t_ops *ops);

#endif
