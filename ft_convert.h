/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_convert.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/28 12:21:34 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/30 14:47:11 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_CONVERT_H
# define FT_CONVERT_H

# include "ft_math.h"
# include "ft_string.h"

# define UHEX_BASE "0123456789ABCDEF"
# define LHEX_BASE "0123456789abcdef"
# define DEC_BASE "0123456789"

int	ft_dllputnbr(int fd, long long n);
int	ft_dputptr(int fd, unsigned long n);
int	ft_duiputnbr_base(int fd, unsigned int n, char *base);
int	ft_dulputnbr_base(int fd, unsigned long n, char *base);
int	ft_dfputnbr(int fd, double r, int prec);

#endif
