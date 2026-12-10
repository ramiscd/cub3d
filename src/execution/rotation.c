#include "cub3d.h"

/*
** Rotates dir AND plane by `angle` radians (rotation matrix):
**   x' = x * cos(a) - y * sin(a)
**   y' = x * sin(a) + y * cos(a)
** The old x is saved before being overwritten, because y' needs it.
** Rotating only dir would deform the field of view.
** With the y axis pointing down, a positive angle turns to the right.
*/
void	rotate_player(t_player *player, double angle)
{
	double	old_x;
	double	c;
	double	s;

	c = cos(angle);
	s = sin(angle);
	old_x = player->dir.x;
	player->dir.x = old_x * c - player->dir.y * s;
	player->dir.y = old_x * s + player->dir.y * c;
	old_x = player->plane.x;
	player->plane.x = old_x * c - player->plane.y * s;
	player->plane.y = old_x * s + player->plane.y * c;
}
