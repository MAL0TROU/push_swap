/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:39:48 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:39:02 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "conv.h"
# include "str.h"
# include <stdarg.h>
# include <unistd.h>

# define CHAR 'c'
# define STRING 's'
# define PTR 'p'
# define DEC_INT 'd'
# define INT 'i'
# define UINT 'u'
# define LHEX 'x'
# define UHEX 'X'
# define FLOAT 'f'
# define PERCENT '%'
# define CHARSET "fcspdiuxX%"
# define FLOAT_PREC 2

int	ft_printf(const char *format, ...);
int	ft_dprintf(int fd, const char *format, ...);

#endif
