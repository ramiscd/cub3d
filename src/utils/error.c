/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Writes "Error\n" followed by `msg` and "\n" to STDERR_FILENO.
** Used by both parse_error() and exit_error().
** If `msg` is NULL, only "Error\n" is written.
*/
void	print_error(const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	if (msg)
		ft_putendl_fd((char *)msg, STDERR_FILENO);
}
