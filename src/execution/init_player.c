/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** pos = center of the spawn cell: (spawn.x + 0.5, spawn.y + 0.5).
** Then set_player_direction() with spawn.dir.
*/
void	init_player(t_game *game)
{
	game->player.pos.x = game->scene.spawn.x + 0.5;
	game->player.pos.y = game->scene.spawn.y + 0.5;
	game->player.dir.x = 0;
	game->player.dir.y = 0;
	game->player.plane.x = 0;
	game->player.plane.y = 0;
	set_player_direction(&game->player, game->scene.spawn.dir);
}

/*
** Remember: the y axis grows DOWNWARDS (row index of the grid).
**   'N': dir = ( 0, -1)  plane = ( FOV_PLANE,  0)
**   'S': dir = ( 0,  1)  plane = (-FOV_PLANE,  0)
**   'E': dir = ( 1,  0)  plane = ( 0,  FOV_PLANE)
**   'W': dir = (-1,  0)  plane = ( 0, -FOV_PLANE)
*/
void	set_player_direction(t_player *player, char dir)
{
	if (dir == 'N')
	{
		player->dir.y = -1;
		player->plane.x = FOV_PLANE;
	}
	if (dir == 'S')
	{
		player->dir.y = 1;
		player->plane.x = -FOV_PLANE;
	}
	if (dir == 'E')
	{
		player->dir.x = 1;
		player->plane.y = FOV_PLANE;
	}
	if (dir == 'W')
	{
		player->dir.x = -1;
		player->plane.y = -FOV_PLANE;
	}
}
