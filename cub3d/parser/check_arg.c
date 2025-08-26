/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_arg.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eakman <eakman@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/13 15:05:37 by eakman            #+#    #+#             */
/*   Updated: 2024/07/20 16:45:33 by eakman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"
#include "../../include/libft/libft.h"
#include <unistd.h>
#include <fcntl.h>

void	err_print(char *str)
{
	ft_putstr_fd(str, 2);
	exit(1);
}

int is_cub_control(char *map_name)
{
	int i;

	i = 0;
	while(map_name[i])
		i++;
	if(ft_strncmp(&map_name[i - 4], ".cub", 4) != 0)
	{
		ft_putstr_fd("Error\nMap file must be a .cub file\n", 1);
		return (0);
	}
	return (1);
}
int is_dir_control(char *map_name)
{
	int fd;

	fd = open(map_name, O_RDONLY);
	if(fd == -1)
	{
		ft_putstr_fd("Error\nMap file could not be opened\n", 1);
		return (0);
	}
	close(fd);
	return (1);
}