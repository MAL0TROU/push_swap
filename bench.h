/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:56:22 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/16 18:16:36 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BENCH_H
# define BENCH_H

# include "defs.h"

int	get_bench_status(char **argv, int count);
void	make_bench(double disorder, t_strategy stg, t_ops ops, t_algo algo);
void	print_bench(double disorder, char *stg, char *comp, t_ops ops);

#endif
