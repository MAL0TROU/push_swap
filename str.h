/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:25 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 15:07:26 by oayache          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STR_H
# define STR_H

# include <unistd.h>
# include "gen_utils.h"

int		ft_putstr(char *str);
int		ft_putchar(int c);
int		ft_dputstr(int fd, char *str);
int		ft_dputchar(int fd, int c);

#endif
