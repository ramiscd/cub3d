/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Draws one complete frame into game->frame (game_loop shows it):
**  1. draw_background()
**  2. for each column x in [0, WIN_WIDTH):
**       init_ray() -> init_step() -> perform_dda() -> compute_wall()
**       -> draw_column()
*/
void	render_frame(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	draw_background(game);
	while (x < WIN_WIDTH)
	{
		init_ray(game, &ray, x);
		init_step(game, &ray);
		perform_dda(game, &ray);
		compute_wall(game, &ray);
		draw_column(game, &ray, x);
		x++;
	}
}

/*
** Upper half of the frame  -> scene.ceiling_color.
** Lower half of the frame  -> scene.floor_color.
*/
void	draw_background(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (y < WIN_HEIGHT / 2)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			put_pixel(&game->frame, x, y, game->scene.ceiling_color);
			x++;
		}
		y++;
	}
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			put_pixel(&game->frame, x, y, game->scene.floor_color);
			x++;
		}
		y++;
	}
}
