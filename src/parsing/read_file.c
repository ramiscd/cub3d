/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rdamasce <rdamasce@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 18:38:05 by rdamasce          #+#    #+#             */
/*   Updated: 2026/12/10 18:25:37 by rdamasce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** Reads every line of `fd` until get_next_line returns NULL.
** The first `count` lines are stored in `lines` without their '\n'.
** Any extra line (file grew between the two passes) is freed: reading
** until the end keeps get_next_line's static buffer empty (no leak).
*/
static void	fill_lines(char **lines, int fd, int count)
{
	char	*line;
	char	*newline;
	int		i;

	i = 0;
	line = get_next_line(fd);
	while (line)
	{
		newline = ft_strchr(line, '\n');
		if (newline)
			*newline = '\0';
		if (i < count)
		{
			lines[i] = line;
			i++;
		}
		else
			free(line);
		line = get_next_line(fd);
	}
}

/*
** Reads the whole file and returns it as a NULL-terminated array of strings,
** one per line, WITHOUT the trailing '\n'.
** The array is stored in scene->lines right after the allocation, so
** parse_error() -> free_scene() frees it if anything fails later.
** Errors: ERR_OPEN_FILE, ERR_EMPTY_FILE, ERR_MALLOC (via parse_error).
*/
char	**read_file_lines(t_scene *scene, const char *path)
{
	int	count;
	int	fd;

	count = count_file_lines(path);
	if (count < 0)
		parse_error(scene, ERR_OPEN_FILE);
	if (count == 0)
		parse_error(scene, ERR_EMPTY_FILE);
	scene->lines = ft_calloc(count + 1, sizeof(char *));
	if (!scene->lines)
		parse_error(scene, ERR_MALLOC);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		parse_error(scene, ERR_OPEN_FILE);
	fill_lines(scene->lines, fd, count);
	close(fd);
	return (scene->lines);
}

/*
** Returns the number of lines of the file, or -1 if it can't be opened.
** A directory is rejected first: open() succeeds on it, but read() fails
** and get_next_line would make it look like an empty file.
*/
int	count_file_lines(const char *path)
{
	int		fd;
	int		count;
	char	*line;

	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd >= 0)
		return (close(fd), -1);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (-1);
	count = 0;
	line = get_next_line(fd);
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}
