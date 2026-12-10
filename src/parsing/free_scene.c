/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_scene.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Frees everything the parsing allocated and sets the pointers to NULL:
**  - tex_paths[0..TEX_COUNT-1]
**  - map.grid (free_strs)
**  - lines    (free_strs)
** Must be safe to call on a partially filled scene.
*/
void	free_scene(t_scene *scene)
{
	int	i;

	i = 0;
	while (i < TEX_COUNT)
	{
		free(scene->tex_paths[i]);
		scene->tex_paths[i] = NULL;
		i++;
	}
	free_strs(scene->map.grid);
	scene->map.grid = NULL;
	free_strs(scene->lines);
	scene->lines = NULL;
}
