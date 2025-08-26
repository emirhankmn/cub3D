#include "../../include/cub3d.h"
#include "../../include/libft/libft.h"
#include "../../include/minilibx/mlx.h"

void	err_print(char *str)
{
	ft_putstr_fd(str, 2);
	exit(1);
}

static void data_addr(t_img *img, t_data *data)
{
	// malloc eklencek;
	if (!img->name)
		img->img = mlx_new_image(data->mlx, WIDTH, HEIGHT);
	else
		img->img = mlx_xpm_file_to_image(data->mlx, img->name, &img->width, &img->height);
	if (img->img == NULL)
		err_print("Error");
	img->canvas = mlx_get_data_addr(img->img, &img->bits_per_pixel, &img->line_length, &img->endian);
	if (img->canvas == NULL)
		err_print("Error: Failed to get image data address.\n");
}

void	texture_init(t_data *data)
{
	data->mlx = mlx_init();
	data->win = mlx_new_window(data->mlx, WIDTH, HEIGHT, "cub3d");
	data_addr(&data->bg, data);
	//data_addr(&data->south, data);
	data->west.name = ft_strdup("image/west.xpm");
	data->east.name = ft_strdup("image/east.xpm");
	data_addr(&data->west, data);
	data_addr(&data->east, data);
	//data_addr(&data->north, data);
}


