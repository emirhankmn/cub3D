#include "../include/cub3d.h"
#include <math.h>

void	movement(t_data *data)
{
	double moveSpeed = 0.05;
	double rotSpeed = 0.03;

	if (data->player.is_w)
	{
		if (data->map.map[(int)(data->player.y)][(int)(data->player.x + data->dir.x * moveSpeed)] == '0')
			data->player.x += data->dir.x * moveSpeed;
		if (data->map.map[(int)(data->player.y + data->dir.y * moveSpeed)][(int)(data->player.x)] == '0')
			data->player.y += data->dir.y * moveSpeed;
	}
	if (data->player.is_s)
	{
		if (data->map.map[(int)(data->player.y)][(int)(data->player.x - data->dir.x * moveSpeed)] == '0')
			data->player.x -= data->dir.x * moveSpeed;
		if (data->map.map[(int)(data->player.y - data->dir.y * moveSpeed)][(int)(data->player.x)] == '0')
			data->player.y -= data->dir.y * moveSpeed;
	}
	if (data->player.is_d)
	{
		if (data->map.map[(int)(data->player.y)][(int)(data->player.x + data->dir.y * moveSpeed)] == '0')
			data->player.x += data->dir.y * moveSpeed;
		if (data->map.map[(int)(data->player.y - data->dir.x * moveSpeed)][(int)(data->player.x)] == '0')
			data->player.y -= data->dir.x * moveSpeed;
	}
	if (data->player.is_a)
	{
		if (data->map.map[(int)(data->player.y)][(int)(data->player.x - data->dir.y * moveSpeed)] == '0')
			data->player.x -= data->dir.y * moveSpeed;
		if (data->map.map[(int)(data->player.y + data->dir.x * moveSpeed)][(int)(data->player.x)] == '0')
			data->player.y += data->dir.x * moveSpeed;
	}
	if (data->player.is_r)
	{
		double oldDirX = data->dir.x;
		data->dir.x = data->dir.x * cos(-rotSpeed) - data->dir.y * sin(-rotSpeed);
		data->dir.y = oldDirX * sin(-rotSpeed) + data->dir.y * cos(-rotSpeed);
		double oldPlaneX = data->plane.x;
		data->plane.x = data->plane.x * cos(-rotSpeed) - data->plane.y * sin(-rotSpeed);
		data->plane.y = oldPlaneX * sin(-rotSpeed) + data->plane.y * cos(-rotSpeed);
	}
	if (data->player.is_l)
	{
		double oldDirX = data->dir.x;
		data->dir.x = data->dir.x * cos(rotSpeed) - data->dir.y * sin(rotSpeed);
		data->dir.y = oldDirX * sin(rotSpeed) + data->dir.y * cos(rotSpeed);
		double oldPlaneX = data->plane.x;
		data->plane.x = data->plane.x * cos(rotSpeed) - data->plane.y * sin(rotSpeed);
		data->plane.y = oldPlaneX * sin(rotSpeed) + data->plane.y * cos(rotSpeed);
	}
}

int	key_down(int keycode, t_data *data)
{
	if (keycode == 53)
		exit(1);
	if (keycode == 123)
		data->player.is_l = 1;
	if (keycode == 124)
		data->player.is_r = 1;
	if (keycode == 13)
		data->player.is_w = 1;
	if (keycode == 0)
		data->player.is_a = 1;
	if (keycode == 1)
		data->player.is_s = 1;
	if (keycode == 2)
		data->player.is_d = 1;
	return (0);
}

int	key_up(int keycode, t_data *data)
{
	if (keycode == 123)
		data->player.is_l = 0;
	if (keycode == 124)
		data->player.is_r = 0;
	if (keycode == 13)
		data->player.is_w = 0;
	if (keycode == 0)
		data->player.is_a = 0;
	if (keycode == 1)
		data->player.is_s = 0;
	if (keycode == 2)
		data->player.is_d = 0;
	return (0);
}
