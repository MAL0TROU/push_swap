/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:39:48 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/31 10:52:31 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_DPRINTF_H
# define FT_DPRINTF_H

# include "ft_convert.h"
# include <stdarg.h>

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
# define SIZE_T 'z'
# define CHARSET "fzcspdiuxX%"
# define FLOAT_PREC 2

int	ft_dprintf(int fd, const char *format, ...);

#endif
