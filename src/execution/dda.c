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
** After the hit:
**   perp_dist   = side == 0 ? side_dist.x - delta_dist.x
**                           : side_dist.y - delta_dist.y
**   line_height = (int)(WIN_HEIGHT / perp_dist)
**   draw_start  = -line_height / 2 + WIN_HEIGHT / 2   (clamp to 0)
**   draw_end    =  line_height / 2 + WIN_HEIGHT / 2   (clamp to H - 1)
**   wall_x      = exact hit point on the wall, in [0, 1)
*/
void	compute_wall(t_game *game, t_ray *ray)
{
	(void)game;
	(void)ray;
}
