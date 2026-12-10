/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reads game->keys and moves/rotates the player:
**  W -> forward  ( dir)           S -> backward (-dir)
**  A -> left     ( dir.y, -dir.x) D -> right    (-dir.y,  dir.x)
**  LEFT  -> rotate_player(-ROT_SPEED)
**  RIGHT -> rotate_player( ROT_SPEED)
** Every displacement is multiplied by MOVE_SPEED.
*/
void	update_player(t_game *game)
{
	t_vec	d;

	d.x = game->player.dir.x * MOVE_SPEED;
	d.y = game->player.dir.y * MOVE_SPEED;
	if (game->keys.w)
		move_player(game, d.x, d.y);
	if (game->keys.s)
		move_player(game, -d.x, -d.y);
	if (game->keys.a)
		move_player(game, d.y, -d.x);
	if (game->keys.d)
		move_player(game, -d.y, d.x);
	if (game->keys.left)
		rotate_player(&game->player, -ROT_SPEED);
	if (game->keys.right)
		rotate_player(&game->player, ROT_SPEED);
}

/*
** Moves the player by (dx, dy). x and y are tested separately with
** is_walkable() so the player slides along a wall instead of stopping.
** The test point is pushed WALL_MARGIN further in the direction of the
** movement, so the camera never gets glued to a wall.
*/
void	move_player(t_game *game, double dx, double dy)
{
	t_vec	*pos;
	double	margin;

	pos = &game->player.pos;
	margin = WALL_MARGIN;
	if (dx < 0)
		margin = -WALL_MARGIN;
	if (is_walkable(game, pos->x + dx + margin, pos->y))
		pos->x += dx;
	margin = WALL_MARGIN;
	if (dy < 0)
		margin = -WALL_MARGIN;
	if (is_walkable(game, pos->x, pos->y + dy + margin))
		pos->y += dy;
}

/*
** Returns 1 if (x, y) is inside the map and the cell is MAP_EMPTY.
** Walls and MAP_VOID are not walkable. The spawn char was already
** replaced by MAP_EMPTY by the parsing. Returns 0 otherwise.
*/
int	is_walkable(t_game *game, double x, double y)
{
	t_map	*map;

	map = &game->scene.map;
	if (x < 0 || y < 0 || x >= map->width || y >= map->height)
		return (0);
	return (map->grid[(int)y][(int)x] == MAP_EMPTY);
}
