/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_elements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Sends an element line to its parser. ELEM_NO..ELEM_EA have the same
** values as TEX_NO..TEX_EA (same order in structs.h), so the element type
** is used directly as the texture index. ELEM_EMPTY does nothing.
*/
static void	dispatch_element(t_scene *scene, t_elem type, const char *line)
{
	if (type <= ELEM_EA)
		parse_texture(scene, (t_tex_id)type, line);
	else if (type == ELEM_FLOOR)
		parse_color(scene, &scene->floor_color, line);
	else if (type == ELEM_CEILING)
		parse_color(scene, &scene->ceiling_color, line);
}

/*
** Walks scene->lines until the first map line, parsing every element
** (textures and colors may come in any order, with empty lines between).
**  - unknown line                              -> ERR_UNKNOWN_ID.
**  - map starts before the 6 elements are set  -> ERR_MISSING_ID.
**  - end of file without a map line            -> ERR_MISSING_ID if an
**    element is missing, otherwise ERR_NO_MAP.
** Returns the index of the first map line.
*/
int	parse_elements(t_scene *scene)
{
	t_elem	type;
	int		i;

	i = 0;
	while (scene->lines[i])
	{
		type = get_element_type(scene->lines[i]);
		if (type == ELEM_MAP)
		{
			if (!all_elements_set(scene))
				parse_error(scene, ERR_MISSING_ID);
			return (i);
		}
		if (type == ELEM_INVALID)
			parse_error(scene, ERR_UNKNOWN_ID);
		dispatch_element(scene, type, scene->lines[i]);
		i++;
	}
	if (!all_elements_set(scene))
		parse_error(scene, ERR_MISSING_ID);
	parse_error(scene, ERR_NO_MAP);
	return (-1);
}

/*
** Classifies a line. The identifiers are checked before the map because
** "WE 01" is made only of map chars. The identifier must be followed by
** a space: "F220,0,0" is ELEM_INVALID.
** ids[] is in the same order as ELEM_NO..ELEM_CEILING.
*/
t_elem	get_element_type(const char *line)
{
	static const char	*ids[] = {"NO ", "SO ", "WE ", "EA ", "F ", "C "};
	const char			*start;
	int					i;

	if (is_empty_line(line))
		return (ELEM_EMPTY);
	start = skip_spaces(line);
	i = 0;
	while (i <= ELEM_CEILING)
	{
		if (ft_strncmp(start, ids[i], ft_strlen(ids[i])) == 0)
			return ((t_elem)i);
		i++;
	}
	if (is_map_line(line))
		return (ELEM_MAP);
	return (ELEM_INVALID);
}

/*
** Returns 1 if the 4 textures and the 2 colors were set, 0 otherwise.
*/
int	all_elements_set(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		if (!scene->tex_paths[i])
			return (0);
		i++;
	}
	return (scene->floor_color != -1 && scene->ceiling_color != -1);
}
