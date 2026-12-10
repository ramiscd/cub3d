/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Sets every field of the scene to its "not set" value:
**  - tex_paths[i] -> NULL
**  - floor_color / ceiling_color -> -1
**  - map.grid -> NULL, map.width / map.height -> 0
**  - spawn -> x = -1, y = -1, dir = '\0'
**  - lines -> NULL
** ft_bzero sets everything to 0 / NULL, then the -1 fields are set.
*/
void	init_scene(t_scene *scene)
{
	ft_bzero(scene, sizeof(t_scene));
	scene->floor_color = -1;
	scene->ceiling_color = -1;
	scene->spawn.x = -1;
	scene->spawn.y = -1;
}

/*
** Entry point of the parsing. Never returns on error.
**  1. init_scene()
**  2. check_args()             -> argc == 2 and ".cub" extension
**  3. read_file_lines()        -> scene->lines
**  4. parse_elements()         -> returns the index of the first map line
**  5. parse_map()              -> builds scene->map (padded rectangle)
**  6. validate_map_chars(), find_spawn(), validate_map_closed()
**  7. free scene->lines (no longer needed after parsing)
*/
void	parse_scene(t_scene *scene, int argc, char **argv)
{
	int	map_start;

	init_scene(scene);
	check_args(scene, argc, argv);
	scene->lines = read_file_lines(scene, argv[1]);
	map_start = parse_elements(scene);
	parse_map(scene, map_start);
	validate_map_chars(scene);
	find_spawn(scene);
	validate_map_closed(scene);
	free_strs(scene->lines);
	scene->lines = NULL;
}

/*
** Prints "Error\n<msg>\n" (print_error), frees the scene (free_scene)
** and exits with EXIT_FAILURE.
*/
void	parse_error(t_scene *scene, const char *msg)
{
	print_error(msg);
	free_scene(scene);
	exit(EXIT_FAILURE);
}
