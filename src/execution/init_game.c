#include "cub3d.h"

/*
** Called once, right after parse_scene().
** TODO (in this order):
**  1. init_window()   -> mlx_init + mlx_new_window
**  2. init_frame()    -> off-screen image the size of the window
**  3. load_textures() -> the 4 wall textures from scene.tex_paths
**  4. init_player()   -> position / direction / camera plane from scene.spawn
** On failure: exit_error() with the matching ERR_MLX_* message.
*/
void	init_game(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->frame.ptr = NULL;
	game->frame.addr = NULL;
	game->scene.ceiling_color = 0x072246;
	game->scene.floor_color = 0xA9A9A9;
	init_window(game);
	init_frame(game);
	init_player(game);
	load_textures(game);
}

/*
** game->mlx = mlx_init();
** game->win = mlx_new_window(..., WIN_WIDTH, WIN_HEIGHT, WIN_TITLE);
*/
void	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		exit_error(game, ERR_MLX_INIT);
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, WIN_TITLE);
	if (!game->win)
		exit_error(game, ERR_MLX_WINDOW);
}

/*
** game->frame.ptr = mlx_new_image(..., WIN_WIDTH, WIN_HEIGHT);
** game->frame.addr = mlx_get_data_addr(...);
** Every frame is drawn here and then pushed with mlx_put_image_to_window.
*/
void	init_frame(t_game *game)
{
	game->frame.ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->frame.ptr)
		exit_error(game, ERR_MLX_IMAGE);
	game->frame.addr = mlx_get_data_addr(game->frame.ptr,
			&game->frame.bpp, &game->frame.line_len, &game->frame.endian);
}
