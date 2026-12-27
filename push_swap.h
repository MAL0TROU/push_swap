/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/25 15:15:21 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 15:15:26 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "defs.h"
# include "parser.h"
# include "bench.h"
# include "gen_utils.h"
# include "stack_utils.h"

void	sa(t_stack *stack, t_ops *ops);
void	sb(t_stack *stack, t_ops *ops);
void	ss(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	pa(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	pb(t_stack *stack_b, t_stack *stack_a, t_ops *ops);
void	ra(t_stack *stack, t_ops *ops);
void	rb(t_stack *stack, t_ops *ops);
void	rr(t_stack *stack_a, t_stack *stack_b, t_ops *ops);
void	rra(t_stack *stack, t_ops *ops);
void	rrb(t_stack *stack, t_ops *ops);
void	rrr(t_stack *stack_a, t_stack *stack_b, t_ops *ops);

#endif
