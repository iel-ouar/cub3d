/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:42:56 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/06 15:56:23 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	get_pixel(t_image *image, int y, int x)
{
	char	*dst;

	if (x < 0 || x >= image->width || y < 0 || y >= image->height)
		return (-1);
	dst = image->addr + (y * image->size_line + x * (image->bpp / 8));
	return (*(int *)dst);
}

void	put_pixel(t_image *image, int y, int x, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = image->addr + (y * image->size_line + x * (image->bpp / 8));
	*(unsigned int *)dst = color;
}

double	circular_value(double v1, double v2)
{
	double	result;

	result = fmod(v1, v2);
	if (result < 0)
		result += v2;
	return (result);
}

void	init_ray_struct(t_ray *ray, t_game *game, t_player *player,
	bool first_time)
{
	if (first_time)
	{
		ft_bzero(ray, sizeof(t_ray));
		ray->textures = &game->textures;
		ray->angle = circular_value(player->angle + FOV / 2, 360);
		ray->step = FOV / WIDTH;
	}
	ray->hor.dis = INT_MAX;
	ray->ver.dis = INT_MAX;
	ray->_sin = -sin(ray->angle / DEG);
	ray->_cos = cos(ray->angle / DEG);
}

bool	is_wall(double y, double x, t_map *map)
{
	int (mapY), (mapX);
	mapY = (int)(y / BLOCK);
	mapX = (int)(x / BLOCK);
	if (mapY < 0 || mapY >= map->map_h || mapX < 0 || mapX >= map->map_w[mapY])
		return (true);
	return (map->map[mapY][mapX] == '1');
}
