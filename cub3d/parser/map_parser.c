/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eakman <eakman@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/13 13:51:14 by eakman            #+#    #+#             */
/*   Updated: 2024/07/20 18:55:30 by eakman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

//filr_letter_end.cub
//ayri hata mesaji bastirmak lazim.sayi disi bir girdi olunca 0 donduruyor.
//atoi buna dikkat etmek lazim.
//freelencek.// "virgul" kontrolu yapilacak.//split.
//freelencek(map olusturulurken ki split).
//farkli bir karakterin kontrolunde sikinti var yer acma ile alakali.

#include "../../include/cub3d.h"
#include "../../include/libft/libft.h"
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>

void	set_rgb2(int *rgb, t_data *data, char *str)
{
	if ((rgb[0] < 0 || rgb[0] > 255) || (rgb[1] < 0 || rgb[1] > 255)
		|| (rgb[2] < 0 || rgb[2] > 255))
		err_print("Error\nRGB values must be between 0 and 255\n");
	if (ft_strncmp(str, "F", 1) == 0)
	{
		data->floor = (rgb[0] << 16) + (rgb[1] << 8) + rgb[2];
		data->check.f++;
	}
	else if (ft_strncmp(str, "C", 1) == 0)
	{
		data->ceiling = (rgb[0] << 16) + (rgb[1] << 8) + rgb[2];
		data->check.c++;
	}
}

int	if_split_error(char **split)
{
	int	i;

	i = 0;
	while (split[i])
		i++;
	if (i != 3)
		return (1);
	return (0);
}

void	set_rgb(char *line, t_data *data, char *str)
{
	char	**split;
	int		rgb[3];

	line = ft_strtrim(line, " ");
	if (track_malloc_add(line, &data->malloc))
		exit(1);
	if (ft_strncmp(line, str, 1) == 0)
	{
		line = ft_strtrim(line + 1, " ");
		if (track_malloc_add(line, &data->malloc))
			exit(1);
		split = ft_split(line, ',');
		if (if_split_error(split))
			err_print("Error\nsplit error\n");
		rgb[0] = ft_atoi(split[0]);
		rgb[1] = ft_atoi(split[1]);
		rgb[2] = ft_atoi(split[2]);
		free(split);
		set_rgb2(rgb, data, str);
	}
}

int	is_xpm_control(char *line)
{
	int	i;

	i = 0;
	while (line[i] && line[i] != '\n')
		i++;
	while (i > 0 && (line[i - 1] == ' ' || line[i - 1] == '\n'))
		i--;
	if (i >= 4 && !ft_strncmp(&line[i - 4], ".xpm", 4))
		return (1);
	return (0);
}

int	validate_directions(t_data *data)
{
	if (data->check.no != 1)
		err_print("Error\nNO direction is missing\n");
	if (data->check.so != 1)
		err_print("Error\nSO direction is missing\n");
	if (data->check.we != 1)
		err_print("Error\nWE direction is missing\n");
	if (data->check.ea != 1)
		err_print("Error\nEA direction is missing\n");
	if (data->check.f != 1)
		err_print("Error\nFloor color is missing\n");
	if (data->check.c != 1)
		err_print("Error\nCeiling color is missing\n");
	if (data->floor == -1 || data->ceiling == -1)
		err_print("Error\nFloor or ceiling color is missing\n");
	return (1);
}

void	map_parser_prosses_ea(char *line, t_data *data, char **dest)
{
	line = ft_strtrim(line, " ");
	if (track_malloc_add(line, &data->malloc))
		exit(1);
	if (ft_strncmp(line, "EA", 2) == 0)
	{
		line = ft_strtrim(line + 2, " ");
		if (track_malloc_add(line, &data->malloc))
			exit(1);
		line = ft_strtrim(line, " ");
		if (track_malloc_add(line, &data->temp_malloc))
			exit(1);
		*dest = line;
		if (!is_xpm_control(line))
			err_print("Error\nEA File must be .xpm\n");
		data->check.ea++;
	}
}

void	map_parser_prosses_we(char *line, t_data *data, char **dest)
{
	line = ft_strtrim(line, " ");
	if (track_malloc_add(line, &data->malloc))
		exit(1);
	if (ft_strncmp(line, "WE", 2) == 0)
	{
		line = ft_strtrim(line + 2, " ");
		if (track_malloc_add(line, &data->malloc))
			exit(1);
		line = ft_strtrim(line, " ");
		if (track_malloc_add(line, &data->temp_malloc))
			exit(1);
		*dest = line;
		if (!is_xpm_control(line))
			err_print("Error\nWE File must be .xpm\n");
		data->check.we++;
	}
}

void	map_parser_prosses_so(char *line, t_data *data, char **dest)
{
	line = ft_strtrim(line, " ");
	if (track_malloc_add(line, &data->malloc))
		exit(1);
	if (ft_strncmp(line, "SO", 2) == 0)
	{
		line = ft_strtrim(line + 2, " ");
		if (track_malloc_add(line, &data->malloc))
			exit(1);
		line = ft_strtrim(line, " ");
		if (track_malloc_add(line, &data->temp_malloc))
			exit(1);
		*dest = line;
		if (!is_xpm_control(line))
			err_print("Error\nSO File must be .xpm\n");
		data->check.so++;
	}
}

void	map_parser_prosses_no(char *line, t_data *data, char **dest)
{
	line = ft_strtrim(line, " ");
	if (track_malloc_add(line, &data->malloc))
		exit(1);
	if (ft_strncmp(line, "NO", 2) == 0)
	{
		line = ft_strtrim(line + 2, " ");
		if (track_malloc_add(line, &data->malloc))
			exit(1);
		line = ft_strtrim(line, " ");
		if (track_malloc_add(line, &data->temp_malloc))
			exit(1);
		*dest = line;
		if (!is_xpm_control(line))
			err_print("Error\nNO File must be .xpm\n");
		data->check.no++;
	}
}

int	if_map(char *line)
{
	int	i;

	i = 0;
	while (line[i] == ' ')
		i++;
	if (line[i] == '1' || line[i] == '0')
		return (1);
	return (0);
}

int	undefined_value_in_map(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '1' && map[i][j] != '0' && map[i][j] != 'N' &&
				map[i][j] != 'S' && map[i][j] != 'W' && map[i][j] != 'E' &&
				map[i][j] != ' ')
			{
				printf("%d\n",map[i][j]);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}

int	map_env(char **map, int i, int j)
{
	int	row;
	int	col;

	row = 0;
	col = 0;
	while (map[row])
		row++;
	while (map[i][col])
		col++;
	if (map[i][j] == '0' || map[i][j] == 'N' || map[i][j] == 'S'
		|| map[i][j] == 'W' || map[i][j] == 'E')
	{
		if (i - 1 < 0 || j - 1 < 0)
			return (1);
		if (row <= i + 1 || col <= j + 1)
			return (1);
		if (map[i - 1][j] == ' ' || map[i + 1][j] == ' ' ||
			map[i][j - 1] == ' ' || map[i][j + 1] == ' ' ||
			map[i-1][j] == '\n' || map[i+1][j] == '\n' ||
			map[i][j-1] == '\n' || map[i][j+1] == '\n' ||
			map[i - 1][j] == '\0' || map[i + 1][j] == '\0' ||
			map[i][j - 1] == '\0' || map[i][j + 1] == '\0')
			return (1);
	}
	return (0);
}

static int	player_control(char c, t_data *data, int i, int j)
{
	static int	player_count = 0;

	if (c == 'N' || c == 'S' || c == 'W' || c == 'E')
	{
		data->player.x = i;
		data->player.y = j;
		player_count++;
	}
	if (player_count > 1)
	{
		err_print("Error\nThere can be only one player\n");
		return (1);
	}
	return (0);
}

int	is_map_valid(char **map, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (player_control(map[i][j], data, i, j))
				return (1);
			if (map[i][j] == '0' || map[i][j] == 'N' || map[i][j] == 'S' ||
				map[i][j] == 'W' || map[i][j] == 'E')
			{
				if (map_env(map, i, j))
					err_print("Error\nMap is not surrounded by walls\n");
			}
			j++;
		}
		i++;
	}
	if (data->player.x == -1 || data->player.y == -1)
		err_print("Error\nPlayer is missing\n");
	return (0);
}
int	not_floor_ceil(char **map)
{
	int	i;
	int	j;
	int	k;

	i = 0;
	k = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == '0')
				k++;
			j++;
		}
		i++;
	}
	if (k == 0)
		return (1);
	return (0);
}

int	map_control(char **map, t_data *data)
{
	if (!undefined_value_in_map(map))
	{
		err_print("Error\nThere is an undefined value in the map\n");
		return (1);
	}
	if (not_floor_ceil(map))
	{
		err_print("Error\nNot floor\n");
		return (1);
	}
	if (is_map_valid(map, data))
	{
		err_print("Error\nMap is invalid\n");
		return (1);
	}
	return (0);
}

int	map_parser(char *map_name, t_data *data)
{
	int		fd;
	char	*line;
	char	*ana;

	ana = ft_strdup("");
	fd = open(map_name, O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd("Error\nMap file could not be opened\n", 1);
		return (0);
	}
	while (get_next_line(fd, &line) > 0)
	{
		if (if_map(line))
			ana = ft_strjoin(ana, line);
		free(line);
	}
	free(line);
	close(fd);
	data->map.map = NULL;
	data->map.map = ft_split(ana, '\n');
	if (map_control(data->map.map, data))
		return (0);
	return (1);
}

int	map_parser_direction(char *map_name, t_data *data)
{
	int		fd;
	char	*line;

	fd = open(map_name, O_RDONLY);
	if (fd == -1)
		err_print("Error\nMap file could not be opened\n");
	while (get_next_line(fd, &line) > 0)
	{
		data->check.line_count++;
		map_parser_prosses_no(line, data, &data->north.name);
		map_parser_prosses_so(line, data, &data->south.name);
		map_parser_prosses_we(line, data, &data->west.name);
		map_parser_prosses_ea(line, data, &data->east.name);
		set_rgb(line, data, "F");
		set_rgb(line, data, "C");
		if (if_map(line))
			break;
	}
	close(fd);
	if (data->check.line_count == 0)
		err_print("Error\nMap file is empty\n");
	return (validate_directions(data));
}

void	init_check(t_check *check, t_data *data)
{
	check->no = 0;
	check->so = 0;
	check->we = 0;
	check->ea = 0;
	check->f = 0;
	check->c = 0;
	check->line_count = 0;
	data->floor = -1;
	data->ceiling = -1;
	data->player.x = -1;
	data->player.y = -1;
}

int	parser(char **av, t_data *data)
{
	init_check(&data->check, data);
	if (is_dir_control(av[1]) == 0 || is_cub_control(av[1]) == 0)
		return (0);
	if (map_parser_direction(av[1], data) == 0)
		return (0);
	if (map_parser(av[1], data) == 0)
		return (0);
	return (1);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
		err_print("Error\nArgumant number is not\n");
	parser(av, &data);
	return (0);
}
