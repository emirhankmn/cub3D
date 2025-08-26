#include "../include/cub3d.h"
#include "../include/minilibx/mlx.h"

void render_column(t_data *g, int x)
{
	int y;
	int texture_y;
	char *dst;
	char *src;
	int color;

	y = 0;
	while (y < HEIGHT)
	{
		if (y < g->draw_start)
		{
			color = 0x87CEEB; // Sky color (Light Blue)
		}
		else if (y >= g->draw_start && y <= g->draw_end)
		{
			// Calculate texture position and get the color from the texture
			if (g->side == 0)
			{
				if (g->raydir.x > 0)  // EAST
				{
					texture_y = (int)g->textpos & (g->east.height - 1);
					g->textpos += g->stepa;
					src = g->east.canvas + (texture_y * g->east.line_length + g->text_x * (g->east.bits_per_pixel / 8));
					color = *(unsigned int *)src;
					//color = 0xFF0000;
				}
				else
				{
					texture_y = (int)g->textpos & (g->west.height - 1);
					g->textpos += g->stepa;
					src = g->west.canvas + (texture_y * g->west.line_length + g->text_x * (g->west.bits_per_pixel / 8));
					color = *(unsigned int *)src;
				}
			}
			else
			{
				if (g->raydir.y > 0)
					color = 0x3322FF; // South-facing wall (Blue)
				else
					color = 0xFFFFA0; // North-facing wall (Yellow)
			}
		}
		else
		{
			color = 0x228B22; // Floor color (Forest Green)
		}

		dst = g->bg.canvas + (y * g->bg.line_length + x * (g->bg.bits_per_pixel / 8));
		*(unsigned int *)dst = color;

		y++;
	}
}

void	cast_ray(t_data *data)
{
	int x;

	x = 0;
	while (x < WIDTH)
	{
		initialize_ray_direction(data, x);
		set_step_and_side(data);
		perform_dda(data);
		calc_draw_params(data);
		render_column(data, x);
		x++;
	}
	mlx_put_image_to_window(data->mlx, data->win, data->bg.img, 0, 0);
}

int game_loop(t_data *data)
{
	movement(data);
	cast_ray(data);
	return (0);
}
