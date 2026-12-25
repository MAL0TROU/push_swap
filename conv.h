/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conv.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 16:42:53 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:08:30 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONV_H
# define CONV_H

# include <limits.h>
# include "ft_math.h"

# define UHEX_BASE "0123456789ABCDEF"
# define LHEX_BASE "0123456789abcdef"
# define DEC_BASE "0123456789"

int	ft_dllputnbr(int fd, long long n);
int	ft_dputptr(int fd, unsigned long n);
int	ft_duiputnbr_base(int fd, unsigned int n, char *base);
int	ft_dulputnbr_base(int fd, unsigned long n, char *base);
int	ft_dfputnbr(int fd, double r, int prec);

#endif
