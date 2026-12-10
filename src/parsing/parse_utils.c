/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns 1 if the line is empty or contains only spaces, 0 otherwise.
** Only ' ' counts as a space: a tab makes the line non-empty (and invalid).
*/
int	is_empty_line(const char *line)
{
	return (*skip_spaces(line) == '\0');
}

/*
** Returns a pointer to the first char of `str` that is not a space (' ').
** If `str` has only spaces, returns a pointer to its '\0'.
*/
char	*skip_spaces(const char *str)
{
	while (*str == ' ')
		str++;
	return ((char *)str);
}

/*
** Returns 1 if the line is a map line: not empty and made only of
** chars in MAP_VALID_CHARS. Returns 0 otherwise.
*/
int	is_map_line(const char *line)
{
	if (is_empty_line(line))
		return (0);
	while (*line)
	{
		if (!ft_strchr(MAP_VALID_CHARS, *line))
			return (0);
		line++;
	}
	return (1);
}
