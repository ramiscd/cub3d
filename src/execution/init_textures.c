#include "cub3d.h"

/*
** Calls load_texture() for each id in [0, TEX_COUNT), using
** game->scene.tex_paths[id] -> game->textures[id].
*/
void	load_textures(t_game *game)
{
	game->textures[0] = (t_img){0};
	game->textures[1] = (t_img){0};
	game->textures[2] = (t_img){0};
	game->textures[3] = (t_img){0};
	load_texture(game, &game->textures[0], game->scene.tex_paths[0]);
	load_texture(game, &game->textures[1], game->scene.tex_paths[1]);
	load_texture(game, &game->textures[2], game->scene.tex_paths[2]);
	load_texture(game, &game->textures[3], game->scene.tex_paths[3]);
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
