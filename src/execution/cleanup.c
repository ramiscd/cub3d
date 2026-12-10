/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Clean shutdown, used by ESC, the red cross and the end of main:
**  1. destroy_images()
**  2. mlx_destroy_window()
**  3. mlx_destroy_display() + free(mlx)   (Linux only)
**  4. free_scene()
**  5. exit(status)
** Every pointer may be NULL (partial initialization): check before freeing.
*/
int	exit_game(t_game *game, int status)
{
	destroy_images(game);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	free_scene(&game->scene);
	exit(status);
	return (status);
}

/*
** print_error(msg) then exit_game(game, EXIT_FAILURE).
*/
void	exit_error(t_game *game, const char *msg)
{
	print_error(msg);
	exit_game(game, EXIT_FAILURE);
}

/*
** mlx_destroy_image() on game->frame and on each game->textures[i].
*/
void	destroy_images(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < TEX_COUNT)
	{
		if (game->textures[i].ptr)
			mlx_destroy_image(game->mlx, game->textures[i].ptr);
		i++;
	}
}
