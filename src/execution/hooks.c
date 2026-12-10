/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrosembe <mrosembe@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
** Sets the flag of `keycode` in game->keys to `value`.
** Only the matching key changes: the others keep their state, so
** several keys can be held at the same time (walk + turn).
*/
static void	set_key(t_game *game, int keycode, int value)
{
	if (keycode == KEY_W)
		game->keys.w = value;
	else if (keycode == KEY_A)
		game->keys.a = value;
	else if (keycode == KEY_S)
		game->keys.s = value;
	else if (keycode == KEY_D)
		game->keys.d = value;
	else if (keycode == KEY_LEFT)
		game->keys.left = value;
	else if (keycode == KEY_RIGHT)
		game->keys.right = value;
}

/*
** KEY_ESC -> exit_game(game, EXIT_SUCCESS).
** W/A/S/D/LEFT/RIGHT -> set the matching flag in game->keys to 1.
*/
int	on_key_press(int keycode, t_game *game)
{
	if (keycode == KEY_ESC)
		exit_game(game, EXIT_SUCCESS);
	set_key(game, keycode, 1);
	return (0);
}

/*
** W/A/S/D/LEFT/RIGHT -> set the matching flag in game->keys to 0.
*/
int	on_key_release(int keycode, t_game *game)
{
	set_key(game, keycode, 0);
	return (0);
}

/*
** Red cross of the window -> exit_game(game, EXIT_SUCCESS).
** exit_game() already destroys the window.
*/
int	on_close(t_game *game)
{
	exit_game(game, EXIT_SUCCESS);
	return (0);
}
