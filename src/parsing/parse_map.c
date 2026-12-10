/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** The map is the block of non-empty lines that starts at `start`.
** Checks what comes after the first line of the map:
**  - an element (NO, SO, WE, EA, F, C) inside the block   -> ERR_MAP_NOT_LAST.
**  - empty lines followed by more map lines               -> ERR_MAP_EMPTY_LINE.
**  - empty lines followed by anything else                -> ERR_MAP_NOT_LAST.
** Empty lines at the end of the file are accepted.
*/
static void	check_map_end(t_scene *scene, int start)
{
	char	**lines;
	int		i;

	lines = scene->lines;
	i = start;
	while (lines[i] && !is_empty_line(lines[i]))
	{
		if (get_element_type(lines[i]) <= ELEM_CEILING)
			parse_error(scene, ERR_MAP_NOT_LAST);
		i++;
	}
	while (lines[i] && is_empty_line(lines[i]))
		i++;
	if (!lines[i])
		return ;
	if (is_map_line(lines[i]))
		parse_error(scene, ERR_MAP_EMPTY_LINE);
	parse_error(scene, ERR_MAP_NOT_LAST);
}

/*
** Builds scene->map from scene->lines[start..]: a rectangular grid of
** map.height rows of map.width chars each, NULL-terminated.
** The grid is stored in the scene right after the allocation, so
** parse_error() -> free_scene() frees the rows already copied.
*/
void	parse_map(t_scene *scene, int start)
{
	int	y;

	check_map_end(scene, start);
	get_map_size(scene, start);
	scene->map.grid = ft_calloc(scene->map.height + 1, sizeof(char *));
	if (!scene->map.grid)
		parse_error(scene, ERR_MALLOC);
	y = 0;
	while (y < scene->map.height)
	{
		scene->map.grid[y] = pad_map_line(scene, scene->lines[start + y]);
		if (!scene->map.grid[y])
			parse_error(scene, ERR_MALLOC);
		y++;
	}
}

/*
** height = number of lines of the map block (until the first empty line
**          or the end of the file).
** width  = length of the longest of those lines.
*/
void	get_map_size(t_scene *scene, int start)
{
	int	i;
	int	len;

	scene->map.width = 0;
	i = start;
	while (scene->lines[i] && !is_empty_line(scene->lines[i]))
	{
		len = ft_strlen(scene->lines[i]);
		if (len > scene->map.width)
			scene->map.width = len;
		i++;
	}
	scene->map.height = i - start;
}

/*
** Returns a malloc'ed copy of `line` padded with MAP_VOID up to map.width,
** or NULL if malloc fails.
*/
char	*pad_map_line(t_scene *scene, const char *line)
{
	char	*row;

	row = malloc(scene->map.width + 1);
	if (!row)
		return (NULL);
	ft_memset(row, MAP_VOID, scene->map.width);
	row[scene->map.width] = '\0';
	ft_memcpy(row, line, ft_strlen(line));
	return (row);
}
