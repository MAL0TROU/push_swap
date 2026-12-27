/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gen_utils.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhmichi <mhmichi@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 14:56:53 by mhmichi           #+#    #+#             */
/*   Updated: 2026/12/25 16:53:06 by mhmichi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GEN_UTILS_H
# define GEN_UTILS_H

# include "defs.h"
# include "libft.h"

void	free_tr(void ***ptr);
void	free_db(void **ptr);
int		get_nparts(char *s, char c);
double	compute_disorder(t_stack *a);
char	***split_args(int argc, char **argv);

#endif
