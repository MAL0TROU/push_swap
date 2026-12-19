/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 12:00:25 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/19 12:04:47 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STR_H
# define STR_H

# include <unistd.h>

int		ft_putstr(char *str);
int		ft_putchar(int c);
int		ft_dputstr(int fd, char *str);
int		ft_dputchar(int fd, int c);

#endif
