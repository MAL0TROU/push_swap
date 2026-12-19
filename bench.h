/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:56:22 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 11:59:19 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BENCH_H
# define BENCH_H

# include "defs.h"
# include "ft_printf.h"

void	make_bench(double disorder, t_strategy stg, t_ops ops, t_algo algo);
void	print_bench(double disorder, char *stg, char *comp, t_ops ops);

#endif
