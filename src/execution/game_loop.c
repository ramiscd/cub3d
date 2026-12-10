#include "cub3d.h"

/*
** Called by MiniLibX on every iteration of mlx_loop:
**  1. update_player()  -> apply movement/rotation from game->keys
**  2. render_frame()   -> draw the whole scene into game->frame
**  3. mlx_put_image_to_window(mlx, win, frame.ptr, 0, 0)
** The whole scene is redrawn every frame, so minimizing or covering the
** window never leaves it blank.
*/
int	game_loop(t_game *game)
{
	update_player(game);
	render_frame(game);
	mlx_put_image_to_window(game->mlx, game->win,
		game->frame.ptr, 0, 0);
	return (0);
}
