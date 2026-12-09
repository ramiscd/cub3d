#include "cub3d.h"

/*
** Registers every event handler:
**  mlx_hook(win, EVENT_KEY_PRESS,   MASK_KEY_PRESS,   on_key_press,   game);
**  mlx_hook(win, EVENT_KEY_RELEASE, MASK_KEY_RELEASE, on_key_release, game);
**  mlx_hook(win, EVENT_DESTROY,     MASK_NONE,        on_close,       game);
**  mlx_loop_hook(mlx, game_loop, game);
*/
void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, EVENT_KEY_PRESS, MASK_KEY_PRESS,
		on_key_press, game);
	mlx_hook(game->win, EVENT_KEY_RELEASE, MASK_KEY_RELEASE,
		on_key_release, game);
	mlx_hook(game->win, EVENT_DESTROY, MASK_NONE,
		on_close, game);
	mlx_loop_hook(game->mlx, game_loop, game);
}

/*
** KEY_ESC -> exit_game(game, EXIT_SUCCESS).
** W/A/S/D/LEFT/RIGHT -> set the matching flag in game->keys to 1.
*/
int	on_key_press(int keycode, t_game *game)
{
	game->keys.w = (keycode == KEY_W);
	game->keys.a = (keycode == KEY_A);
	game->keys.s = (keycode == KEY_S);
	game->keys.d = (keycode == KEY_D);
	game->keys.left = (keycode == KEY_LEFT);
	game->keys.right = (keycode == KEY_RIGHT);
	if (keycode == KEY_ESC)
		exit_game(game, EXIT_SUCCESS);
	return (0);
}

/*
** W/A/S/D/LEFT/RIGHT -> set the matching flag in game->keys to 0.
*/
int	on_key_release(int keycode, t_game *game)
{
	game->keys.w = (keycode == KEY_W);
	game->keys.a = (keycode == KEY_A);
	game->keys.s = (keycode == KEY_S);
	game->keys.d = (keycode == KEY_D);
	game->keys.left = (keycode == KEY_LEFT);
	game->keys.right = (keycode == KEY_RIGHT);
	return (0);
}

/*
** Red cross of the window -> exit_game(game, EXIT_SUCCESS).
*/
int	on_close(t_game *game)
{
	mlx_destroy_window(game->mlx, game->win);
	exit_game(game, EXIT_SUCCESS);
	return (0);
}
