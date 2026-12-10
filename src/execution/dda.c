/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Digital Differential Analysis: jump cell by cell until a wall is hit.
** Loop:
**   if side_dist.x < side_dist.y: advance in x, side = 0
**   else:                         advance in y, side = 1
**   stop when grid[map_y][map_x] == MAP_WALL
*/
void	perform_dda(t_game *game, t_ray *ray)
{
	char	**grid;

	grid = game->scene.map.grid;
	while (grid[ray->map_y][ray->map_x] != MAP_WALL)
	{
		if (ray->side_dist.x < ray->side_dist.y)
		{
			ray->side_dist.x += ray->delta_dist.x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist.y += ray->delta_dist.y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
	}
}

/*
** Exact point where the ray hit the wall, measured ALONG the wall, in [0, 1).
** side == 0 (vertical wall line): the wall runs along y, so use y.
** side == 1 (horizontal wall line): the wall runs along x, so use x.
*/
static double	get_wall_x(t_game *game, t_ray *ray)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = game->player.pos.y + ray->perp_dist * ray->dir.y;
	else
		wall_x = game->player.pos.x + ray->perp_dist * ray->dir.x;
	return (wall_x - floor(wall_x));
}

/*
** After the hit:
**   perp_dist   = side == 0 ? side_dist.x - delta_dist.x
**                           : side_dist.y - delta_dist.y
**                 (distance to the camera plane, not to the player: no
**                 fish-eye effect). Kept above MIN_PERP_DIST so the
**                 division below never explodes.
**   line_height = (int)(WIN_HEIGHT / perp_dist)
**   draw_start  = -line_height / 2 + WIN_HEIGHT / 2   (clamp to 0)
**   draw_end    =  line_height / 2 + WIN_HEIGHT / 2   (clamp to H - 1)
**   tex_id      = which of the 4 textures this face uses
**   wall_x      = exact hit point on the wall, in [0, 1)
*/
void	compute_wall(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
		ray->perp_dist = ray->side_dist.x - ray->delta_dist.x;
	else
		ray->perp_dist = ray->side_dist.y - ray->delta_dist.y;
	if (ray->perp_dist < MIN_PERP_DIST)
		ray->perp_dist = MIN_PERP_DIST;
	ray->line_height = (int)(WIN_HEIGHT / ray->perp_dist);
	ray->draw_start = -ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + WIN_HEIGHT / 2;
	if (ray->draw_end >= WIN_HEIGHT)
		ray->draw_end = WIN_HEIGHT - 1;
	ray->tex_id = select_texture(ray);
	ray->wall_x = get_wall_x(game, ray);
}
