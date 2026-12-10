/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Prepares the ray for screen column x:
**   camera_x   = 2 * x / (double)WIN_WIDTH - 1        (-1 left, +1 right)
**   dir        = player.dir + player.plane * camera_x
**   map_x/y    = (int)player.pos.x / (int)player.pos.y
**   delta_dist = |1 / dir.x|, |1 / dir.y|  (use a huge value if dir is 0)
*/
void	init_ray(t_game *game, t_ray *ray, int x)
{
	ray->camera_x = 2 * x / (double)WIN_WIDTH - 1;
	ray->dir.x = game->player.dir.x + game->player.plane.x * ray->camera_x;
	ray->dir.y = game->player.dir.y + game->player.plane.y * ray->camera_x;
	ray->map_x = (int)game->player.pos.x;
	ray->map_y = (int)game->player.pos.y;
	if (ray->dir.x == 0)
		ray->delta_dist.x = 1e30;
	else
		ray->delta_dist.x = fabs(1 / ray->dir.x);
	if (ray->dir.y == 0)
		ray->delta_dist.y = 1e30;
	else
		ray->delta_dist.y = fabs(1 / ray->dir.y);
}

/*
** Sets step_x/step_y (-1 or +1) and the initial side_dist:
**   dir.x < 0: step_x = -1, side_dist.x = (pos.x - map_x) * delta_dist.x
**   dir.x >= 0: step_x = 1, side_dist.x = (map_x + 1.0 - pos.x) * delta_dist.x
**   (same for y)
*/
void	init_step(t_game *game, t_ray *ray)
{
	t_vec	pos;

	pos = game->player.pos;
	if (ray->dir.x < 0)
	{
		ray->step_x = -1;
		ray->side_dist.x = (pos.x - ray->map_x) * ray->delta_dist.x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist.x = (ray->map_x + 1.0 - pos.x) * ray->delta_dist.x;
	}
	if (ray->dir.y < 0)
	{
		ray->step_y = -1;
		ray->side_dist.y = (pos.y - ray->map_y) * ray->delta_dist.y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist.y = (ray->map_y + 1.0 - pos.y) * ray->delta_dist.y;
	}
}
