/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns 1 if `path` is a regular file that can be opened for reading.
** A directory is rejected first: open() with O_RDONLY succeeds on it.
*/
static int	is_readable_file(const char *path)
{
	int	fd;

	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd >= 0)
		return (close(fd), 0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	close(fd);
	return (1);
}

/*
** `line` is the full line, e.g. "NO   ./textures/north.xpm".
** get_element_type() already checked that, after the leading spaces,
** it starts with a 2-char identifier followed by a space.
**  - texture already set                       -> ERR_DUPLICATE_ID.
**  - path missing, or anything after it        -> ERR_TEXTURE_PATH.
**  - path does not end with ".xpm"             -> ERR_TEXTURE_EXT.
**  - path is not a readable file               -> ERR_TEXTURE_PATH.
** The copy is stored before the checks, so parse_error() frees it.
*/
void	parse_texture(t_scene *scene, t_tex_id id, const char *line)
{
	const char	*path;
	size_t		len;

	if (scene->tex_paths[id])
		parse_error(scene, ERR_DUPLICATE_ID);
	path = skip_spaces(skip_spaces(line) + 2);
	len = 0;
	while (path[len] && path[len] != ' ')
		len++;
	if (len == 0 || !is_empty_line(path + len))
		parse_error(scene, ERR_TEXTURE_PATH);
	scene->tex_paths[id] = ft_substr(path, 0, len);
	if (!scene->tex_paths[id])
		parse_error(scene, ERR_MALLOC);
	if (!has_extension(scene->tex_paths[id], ".xpm"))
		parse_error(scene, ERR_TEXTURE_EXT);
	if (!is_readable_file(scene->tex_paths[id]))
		parse_error(scene, ERR_TEXTURE_PATH);
}
