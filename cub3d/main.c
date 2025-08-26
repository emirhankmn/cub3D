#include "../include/cub3d.h"
#include "../include/libft/libft.h"
#include "../include/minilibx/mlx.h"


int main(int ar, char **av)
{
	t_data data;
	ft_memset(&data, 0, sizeof(t_data));

	texture_init(&data);
	data.map.map = (char **)malloc(sizeof(char *) * 11);
	data.map.map[0] = ft_strdup("1111111111");
	data.map.map[1] = ft_strdup("1000000001");
	data.map.map[2] = ft_strdup("1000000001");
	data.map.map[3] = ft_strdup("1001000001");
	data.map.map[4] = ft_strdup("1000000101");
	data.map.map[5] = ft_strdup("1001000001");
	data.map.map[6] = ft_strdup("1010000001");
	data.map.map[7] = ft_strdup("100P000101");
	data.map.map[8] = ft_strdup("1000000001");
	data.map.map[9] = ft_strdup("1111111111");
	data.map.map[10] = NULL;
	data.map.height = ft_strlen(*data.map.map);
	data.map.width = ft_strlen(data.map.map[0]);
	data.player.x = 5;
	data.player.y = 6;
	data.dir.x = -1;
	data.dir.y = 0;
	data.plane.x = 0;
	data.plane.y = 0.66;
	mlx_hook(data.win, 3, 0, key_up, &data);
	mlx_hook(data.win, 2, 0, key_down, &data);
	mlx_loop_hook(data.mlx, game_loop, &data);
	mlx_loop(data.mlx);
}
