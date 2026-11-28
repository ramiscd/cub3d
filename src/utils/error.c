#include "cub3d.h"

/*
** Writes "Error\n" followed by `msg` and "\n" to STDERR_FILENO.
** Used by both parse_error() and exit_error().
** If `msg` is NULL, only "Error\n" is written.
*/
void	print_error(const char *msg)
{
	write(STDERR_FILENO, "Error\n", 6);
	if (msg)
		ft_putendl_fd((char *)msg, STDERR_FILENO);
}
