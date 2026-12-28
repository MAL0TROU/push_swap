/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_dprintf.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:39:48 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:08:15 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_DPRINTF_H
# define FT_DPRINTF_H

# include "ft_convert.h"
# include "ft_string.h"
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

int	ft_dprintf(int fd, const char *format, ...);

#endif
