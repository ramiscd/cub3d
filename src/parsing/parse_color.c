/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Returns how many times `c` appears in `str`.
*/
static int	count_char(const char *str, char c)
{
	int	count;

	count = 0;
	while (*str)
	{
		if (*str == c)
			count++;
		str++;
	}
	return (count);
}

/*
** Frees the split components before leaving through parse_error(),
** because they are not stored in the scene.
*/
static void	color_error(t_scene *scene, char **parts, const char *msg)
{
	free_strs(parts);
	parse_error(scene, msg);
}

/*
** `line` is the full line, e.g. "F 220,100,0" or "C 225, 30, 0".
** get_element_type() already checked that, after the leading spaces,
** it starts with a 1-char identifier followed by a space.
**  - color already set                         -> ERR_DUPLICATE_ID.
**  - not exactly 2 commas / 3 components       -> ERR_COLOR_FORMAT.
**  - a component that is not 1 to 3 digits     -> ERR_COLOR_FORMAT.
**  - a component greater than 255              -> ERR_COLOR_RANGE.
** On success *dst = 0xRRGGBB.
*/
void	parse_color(t_scene *scene, int *dst, const char *line)
{
	char	**parts;
	int		rgb[3];
	int		i;

	if (*dst != -1)
		parse_error(scene, ERR_DUPLICATE_ID);
	line = skip_spaces(skip_spaces(line) + 1);
	if (count_char(line, ',') != 2)
		parse_error(scene, ERR_COLOR_FORMAT);
	parts = ft_split(line, ',');
	if (!parts)
		parse_error(scene, ERR_MALLOC);
	i = 0;
	while (i < 3)
	{
		if (!parts[i] || parse_color_component(parts[i], &rgb[i]) == FAILURE)
			color_error(scene, parts, ERR_COLOR_FORMAT);
		if (rgb[i] > 255)
			color_error(scene, parts, ERR_COLOR_RANGE);
		i++;
	}
	free_strs(parts);
	*dst = pack_rgb(rgb[0], rgb[1], rgb[2]);
}

/*
** Parses a single component, e.g. "220" or " 100 ".
** Spaces around the number are accepted. The number must have 1 to 3
** digits and nothing else (no sign). Returns SUCCESS and writes the
** value to *out, or FAILURE. The [0,255] range is checked by the caller,
** so it can report ERR_COLOR_RANGE instead of ERR_COLOR_FORMAT.
*/
int	parse_color_component(const char *str, int *out)
{
	int	len;

	str = skip_spaces(str);
	len = 0;
	while (ft_isdigit(str[len]))
		len++;
	if (len == 0 || len > 3 || !is_empty_line(str + len))
		return (FAILURE);
	*out = ft_atoi(str);
	return (SUCCESS);
}

/*
** Packs the components into a single int: 0xRRGGBB.
*/
int	pack_rgb(int r, int g, int b)
{
	return ((r << 16) | (g << 8) | b);
}
