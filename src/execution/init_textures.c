/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_textures.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Calls load_texture() for each id in [0, TEX_COUNT), using
** game->scene.tex_paths[id] -> game->textures[id].
*/
void	load_textures(t_game *game)
{
	int	id;

	id = 0;
	while (id < TEX_COUNT)
	{
		load_texture(game, &game->textures[id], game->scene.tex_paths[id]);
		id++;
	}
}

/*
** img->ptr  = mlx_xpm_file_to_image(mlx, path, &img->width, &img->height);
** img->addr = mlx_get_data_addr(img->ptr, &img->bpp, &img->line_len, ...);
** If ptr is NULL -> exit_error(ERR_TEXTURE_LOAD).
*/
void	load_texture(t_game *game, t_img *img, char *path)
{
	img->ptr = mlx_xpm_file_to_image(game->mlx, path,
			&img->width, &img->height);
	if (!img->ptr)
		exit_error(game, ERR_TEXTURE_LOAD);
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp,
			&img->line_len, &img->endian);
}
