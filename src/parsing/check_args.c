/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Checks the command line:
**  - argc must be exactly 2, otherwise parse_error(ERR_USAGE).
**  - argv[1] must end with ".cub", otherwise parse_error(ERR_EXTENSION).
*/
void	check_args(t_scene *scene, int argc, char **argv)
{
	if (argc != 2)
		parse_error(scene, ERR_USAGE);
	if (!has_extension(argv[1], ".cub"))
		parse_error(scene, ERR_EXTENSION);
}

/*
** Returns 1 if `path` ends with `ext` and has at least one char before it
** (ignoring the directory part), 0 otherwise.
**   "map.cub" -> 1    "dir/map.cub" -> 1
**   ".cub"    -> 0    "dir/.cub"    -> 0    "map.cub.txt" -> 0
*/
int	has_extension(const char *path, const char *ext)
{
	const char	*name;
	size_t		name_len;
	size_t		ext_len;

	name = ft_strrchr(path, '/');
	if (name)
		name++;
	else
		name = path;
	name_len = ft_strlen(name);
	ext_len = ft_strlen(ext);
	if (name_len <= ext_len)
		return (0);
	return (ft_strncmp(name + name_len - ext_len, ext, ext_len) == 0);
}
