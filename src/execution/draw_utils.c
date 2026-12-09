#include "cub3d.h"

/*
** Writes `color` at (x, y) of the image buffer:
**   dst = img->addr + (y * img->line_len + x * (img->bpp / 8))
**   *(unsigned int *)dst = color
** Ignore coordinates outside the image.
*/
void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*pixel;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return ;
	pixel = img->addr + (y * img->line_len
			+ x * (img->bpp / 8));
	*(unsigned int *)pixel = color;
}

/*
** Reads the color at (x, y) of the image buffer (same offset formula).
*/
int	get_pixel(t_img *img, int x, int y)
{
	char	*pixel;

	if (x < 0 || x >= img->width || y < 0 || y >= img->height)
		return (0);
	pixel = img->addr + (y * img->line_len
			+ x * (img->bpp / 8));
	return (*(unsigned int *)pixel);
}