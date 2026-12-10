/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_column.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Row of the texture for the current screen pixel. tex_pos can reach
** tex->height because of rounding, so it is clamped to the last row.
*/
static int	get_tex_y(t_img *tex, double tex_pos)
{
	int	tex_y;

	tex_y = (int)tex_pos;
	if (tex_y >= tex->height)
		tex_y = tex->height - 1;
	if (tex_y < 0)
		tex_y = 0;
	return (tex_y);
}

/*
** Draws the textured wall slice of column x, from draw_start to draw_end.
**   tex     = game->textures[ray->tex_id]
**   tex_x   = get_tex_x()  (the same for the whole column)
**   step    = tex.height / (double)line_height  (texture rows per pixel)
**   tex_pos = (draw_start - WIN_HEIGHT / 2 + line_height / 2) * step
**             (non-zero only when the wall is taller than the screen and
**             draw_start was clamped to 0: the texture starts "in the middle")
*/
void	draw_column(t_game *game, t_ray *ray, int x)
{
	t_img	*tex;
	int		tex_x;
	double	step;
	double	tex_pos;
	int		y;

	tex = &game->textures[ray->tex_id];
	tex_x = get_tex_x(game, ray);
	step = (double)tex->height / ray->line_height;
	tex_pos = (ray->draw_start - WIN_HEIGHT / 2 + ray->line_height / 2)
		* step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		put_pixel(&game->frame, x, y,
			get_pixel(tex, tex_x, get_tex_y(tex, tex_pos)));
		tex_pos += step;
		y++;
	}
}

/*
** Picks the texture from the side that was hit and the ray direction
** ("the texture of the direction you are looking at"):
**   side == 0: dir.x > 0 ? TEX_EA : TEX_WE
**   side == 1: dir.y > 0 ? TEX_SO : TEX_NO
** (see docs/LOGICA_DO_CUB3D.md, "Escolha da textura")
*/
int	select_texture(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir.x > 0)
			return (TEX_EA);
		return (TEX_WE);
	}
	if (ray->dir.y > 0)
		return (TEX_SO);
	return (TEX_NO);
}

/*
** tex_x = (int)(wall_x * tex.width). Looking west or south, wall_x grows
** from the right to the left of the screen, so the texture would be drawn
** backwards: mirror it with tex.width - tex_x - 1.
*/
int	get_tex_x(t_game *game, t_ray *ray)
{
	t_img	*tex;
	int		tex_x;

	tex = &game->textures[ray->tex_id];
	tex_x = (int)(ray->wall_x * tex->width);
	if ((ray->side == 0 && ray->dir.x < 0)
		|| (ray->side == 1 && ray->dir.y > 0))
		tex_x = tex->width - tex_x - 1;
	return (tex_x);
}
