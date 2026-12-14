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
	size_t	pa;
	size_t	pb;
	size_t	ra;
	size_t	rb;
	size_t	rra;
	size_t	rrb;
	size_t	rrr;
}	t_ops;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	INVALID_STG
}	t_strategy;

#endif