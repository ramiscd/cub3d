/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Every char of the grid must be in MAP_VALID_CHARS -> ERR_MAP_CHAR.
*/
void	validate_map_chars(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (y < scene->map.height)
	{
		x = 0;
		while (x < scene->map.width)
		{
			if (!ft_strchr(MAP_VALID_CHARS, scene->map.grid[y][x]))
				parse_error(scene, ERR_MAP_CHAR);
			x++;
		}
		y++;
	}
}

/*
** Saves the spawn found at (y, x). A spawn already saved means the map
** has more than one -> ERR_MULTI_SPAWN.
*/
static void	set_spawn(t_scene *scene, int y, int x)
{
	if (scene->spawn.dir)
		parse_error(scene, ERR_MULTI_SPAWN);
	scene->spawn.x = x;
	scene->spawn.y = y;
	scene->spawn.dir = scene->map.grid[y][x];
}

/*
** Finds the single spawn char (N, S, E, W):
**  - none                -> ERR_NO_SPAWN.
**  - more than one       -> ERR_MULTI_SPAWN (set_spawn).
** Fills scene->spawn (x = column, y = row, dir = the char) and replaces
** the spawn char in the grid with MAP_EMPTY: the player stands on floor.
*/
void	find_spawn(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (y < scene->map.height)
	{
		x = 0;
		while (x < scene->map.width)
		{
			if (ft_strchr(MAP_SPAWN_CHARS, scene->map.grid[y][x]))
				set_spawn(scene, y, x);
			x++;
		}
		y++;
	}
	if (!scene->spawn.dir)
		parse_error(scene, ERR_NO_SPAWN);
	scene->map.grid[scene->spawn.y][scene->spawn.x] = MAP_EMPTY;
}

/*
** For every walkable cell ('0', after the spawn was replaced),
** is_open_cell() must be false, otherwise -> ERR_MAP_OPEN.
*/
void	validate_map_closed(t_scene *scene)
{
	int	y;
	int	x;

	y = 0;
	while (y < scene->map.height)
	{
		x = 0;
		while (x < scene->map.width)
		{
			if (scene->map.grid[y][x] == MAP_EMPTY
				&& is_open_cell(&scene->map, y, x))
				parse_error(scene, ERR_MAP_OPEN);
			x++;
		}
		y++;
	}
}

/*
** Returns 1 if the cell (y, x) touches the "outside": it is on the border
** of the grid, or one of its 4 neighbours (up, down, left, right)
** is MAP_VOID. Returns 0 otherwise.
** The border is checked first, so the neighbours are never out of the grid.
*/
int	is_open_cell(t_map *map, int y, int x)
{
	if (y == 0 || x == 0 || y == map->height - 1 || x == map->width - 1)
		return (1);
	if (map->grid[y - 1][x] == MAP_VOID || map->grid[y + 1][x] == MAP_VOID)
		return (1);
	if (map->grid[y][x - 1] == MAP_VOID || map->grid[y][x + 1] == MAP_VOID)
		return (1);
	return (0);
}
