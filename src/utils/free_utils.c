#include "cub3d.h"

/*
** Frees a NULL-terminated array of strings and the array itself.
** Does nothing if `strs` is NULL.
*/
void	free_strs(char **strs)
{
	int	i;

	if (!strs)
		return ;
	i = 0;
	while (strs[i])
	{
		free(strs[i]);
		i++;
	}
	free(strs);
}
