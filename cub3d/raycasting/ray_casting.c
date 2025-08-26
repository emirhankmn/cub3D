#include "../../include/cub3d.h"
#include <math.h>

void	initialize_ray_direction(t_data *data, int x)
{
	data->camerax = 2 * x / (double)WIDTH - 1;
	data->raydir.x = data->dir.x + data->plane.x * data->camerax;
	data->raydir.y = data->dir.y + data->plane.y * data->camerax;
	data->vmap.x = (int)data->player.x;
	data->vmap.y = (int)data->player.y;
	if (data->raydir.x == 0)
		data->deltadist.x = 1e30;
	else
		data->deltadist.x = fabs(1 / data->raydir.x);
	if (data->raydir.y == 0)
		data->deltadist.y = 1e30;
	else
		data->deltadist.y = fabs(1 / data->raydir.y);
}

void set_step_and_side(t_data *data)
{
	if (data->raydir.x < 0)
	{
		data->step.x = -1;
		data->sidedist.x = (data->player.x - data->vmap.x) * data->deltadist.x;
	}
	else
	{
		data->step.x = 1;
		data->sidedist.x = (data->vmap.x + 1.0 - data->player.x) * data->deltadist.x;
	}
	if (data->raydir.y < 0)
	{
		data->step.y = -1;
		data->sidedist.y = (data->player.y - data->vmap.y) * data->deltadist.y;
	}
	else
	{
		data->step.y = 1;
		data->sidedist.y = (data->vmap.y + 1.0 - data->player.y) * data->deltadist.y;
	}
}

void perform_dda(t_data *data)
{
	data->hit = 0;
	while (data->hit == 0)
	{
		if (data->sidedist.x < data->sidedist.y)
		{
			data->sidedist.x += data->deltadist.x;
			data->vmap.x += data->step.x;
			data->side = 0;
		}
		else
		{
			data->sidedist.y += data->deltadist.y;
			data->vmap.y += data->step.y;
			data->side = 1;
		}
		if (data->map.map[(int)data->vmap.y][(int)data->vmap.x] == '1')
			data->hit = 1;
	}
}

void	set_texture_dimensions(t_data *data, int *tex_height, int *tex_width)
{
	if	(data->side == 0) // Dikey duvar (doğu/batı)
	{
		if (data->raydir.x < 0) // Batıya bakan duvar
			*tex_height = data->west.height;
		else // Doğuya bakan duvar
			*tex_height = data->east.height;
		if (data->raydir.x < 0) // Batıya bakan duvar
			*tex_width = data->west.width;
		else // Doğuya bakan duvar
			*tex_width = data->east.width;
	}
	else // Yatay duvar (kuzey/güney)
	{
		if (data->raydir.y < 0) // Kuzeye bakan duvar
			*tex_height = data->north.height;
		else // Güneye bakan duvar
			*tex_height = data->south.height;
		if (data->raydir.y < 0) // Kuzeye bakan duvar
			*tex_width = data->north.width;
		else // Güneye bakan duvar
			*tex_width = data->south.width;
	}
}

void	calculate_texture_coordinates(t_data *data, int tex_width, int tex_height)
{
	// Duvarın x koordinatını hesapla
	if (data->side == 0)
		data->wallx = data->player.y + data->perp_wall_dist * data->raydir.y;
	else
		data->wallx = data->player.x + data->perp_wall_dist * data->raydir.x;
	data->wallx = data->wallx - (int)data->wallx;

	// Doku x koordinatını hesapla
	data->text_x = (int)(data->wallx * (double)tex_width);
	if (data->side == 0 && data->raydir.x < 0)
		data->text_x = tex_width - data->text_x - 1;
	if (data->side == 1 && data->raydir.y > 0)
		data->text_x = tex_width - data->text_x - 1;

	// Doku adımını hesapla
	data->stepa = 1.0 * tex_height / data->lineheight;

	// Başlangıç doku pozisyonunu hesapla
	data->textpos = (data->draw_start - HEIGHT / 2 + data->lineheight / 2) * data->stepa;
}


void calc_draw_params(t_data *g)
{
	int	tex_width;
	int	tex_height;

	tex_width = 0;
	tex_height = 0;
	set_texture_dimensions(g, &tex_height, &tex_width);
	if (g->side == 0)
		g->perp_wall_dist = (g->vmap.x - g->player.x + (1 - g->step.x) / 2) / g->raydir.x;
	else
		g->perp_wall_dist = (g->vmap.y - g->player.y + (1 - g->step.y) / 2) / g->raydir.y;
	g->lineheight = (int)(HEIGHT / g->perp_wall_dist);
	g->draw_start = -g->lineheight / 2 + HEIGHT / 2;
	if (g->draw_start < 0)
		g->draw_start = 0;
	g->draw_end = g->lineheight / 2 + HEIGHT / 2;
	if (g->draw_end >= HEIGHT)
		g->draw_end = HEIGHT - 1;
	calculate_texture_coordinates(g, tex_width, tex_height);
}
