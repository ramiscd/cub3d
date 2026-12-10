/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# include "libft.h"
# include "mlx.h"

# include "defines.h"
# include "structs.h"
# include "parsing.h"
# include "execution.h"

/* ************************************************************************** */
/*                           SHARED UTILS (src/utils)                         */
/* ************************************************************************** */

/* error.c */
void	print_error(const char *msg);

/* free_utils.c */
void	free_strs(char **strs);

#endif
