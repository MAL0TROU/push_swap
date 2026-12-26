/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defs.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:31:18 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/26 17:22:22 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFS_H
# define DEFS_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>
# include <stdio.h>

# define SPACE ' '
# define BENCH_ARG "--bench"
# define SIMP_ARG "--simple"
# define MEDI_ARG "--medium"
# define COMP_ARG "--complex"
# define ADAP_ARG "--adaptive"

typedef struct s_node
{
	int				val;
	int				rank;
	struct s_node	*prev;
	struct s_node	*next;
}	t_node;

typedef struct s_stack
{
	t_node	*top;
	size_t	size;
}	t_stack;

typedef struct s_ops
{
	size_t	sa;
	size_t	sb;
	size_t	ss;
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rr;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
	size_t	total;
}	t_ops;

typedef enum e_algo
{
	SIMPLE_ALGO,
	MEDIUM_ALGO,
	COMPLEX_ALGO
}	t_algo;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	INVALID_STG
}	t_strategy;

typedef struct s_args
{
	int		*numbers;
	size_t	count;
	t_strategy strategy;
	int		bench;
}	t_args;

typedef struct s_container
{
	t_stack		a;
	t_stack		b;
	t_ops		ops;
	t_algo		algo;
	double		disorder;
	t_args		args;
}	t_container;

#endif
