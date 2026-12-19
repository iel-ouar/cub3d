/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cast_rays.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:41:53 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/06 15:35:02 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

double	find_horizontal_wall(t_ray *ray, t_player *player, t_map *map)
{
	ray->hor.jump = BLOCK;
	ray->hor.image = &ray->textures->south;
	ray->hor.y = floor(player->y / BLOCK) * BLOCK + BLOCK;
	if (ray->_sin < 0)
	{
		ray->hor.image = &ray->textures->north;
		ray->hor.jump = -BLOCK;
		ray->hor.y = floor(player->y / BLOCK) * BLOCK - 0.01;
	}
	ray->hor.hyp = (ray->hor.y - player->y) / ray->_sin;
	ray->hor.x = player->x + ray->hor.hyp * ray->_cos;
	while (!is_wall(ray->hor.y, ray->hor.x, map))
	{
		ray->hor.y += ray->hor.jump;
		ray->hor.hyp = (ray->hor.y - player->y) / ray->_sin;
		ray->hor.x = player->x + ray->hor.hyp * ray->_cos;
	}
	return (ray->hor.hyp);
}

double	find_vertical_wall(t_ray *ray, t_player *player, t_map *map)
{
	ray->ver.jump = BLOCK;
	ray->ver.image = &ray->textures->east;
	ray->ver.x = floor(player->x / BLOCK) * BLOCK + BLOCK;
	if (ray->_cos < 0)
	{
		ray->ver.image = &ray->textures->west;
		ray->ver.jump = -BLOCK;
		ray->ver.x = floor(player->x / BLOCK) * BLOCK - 0.01;
	}
	ray->ver.hyp = (ray->ver.x - player->x) / ray->_cos;
	ray->ver.y = player->y + ray->ver.hyp * ray->_sin;
	while (!is_wall(ray->ver.y, ray->ver.x, map))
	{
		ray->ver.x += ray->ver.jump;
		ray->ver.hyp = (ray->ver.x - player->x) / ray->_cos;
		ray->ver.y = player->y + ray->ver.hyp * ray->_sin;
	}
	return (ray->ver.hyp);
}

void	choose_data_from_shortest_distance(t_ray *ray, t_chosen *chosen)
{
	if (ray->hor.dis < ray->ver.dis)
	{
		chosen->y = ray->hor.y;
		chosen->x = ray->hor.x;
		chosen->axis = 'h';
		chosen->distance = ray->hor.dis;
		chosen->image = ray->hor.image;
	}
	else
	{
		chosen->y = ray->ver.y;
		chosen->x = ray->ver.x;
		chosen->axis = 'v';
		chosen->distance = ray->ver.dis;
		chosen->image = ray->ver.image;
	}
}

void	cast_rays(t_game *game, t_player *player, t_map *map)
{
	t_ray	ray;

	init_ray_struct(&ray, game, player, true);
	while (ray.number < WIDTH)
	{
		init_ray_struct(&ray, game, player, false);
		if (ray.angle != 0 && ray.angle != 180)
			ray.hor.dis = find_horizontal_wall(&ray, player, map);
		if (ray.angle != 90 && ray.angle != 270)
			ray.ver.dis = find_vertical_wall(&ray, player, map);
		choose_data_from_shortest_distance(&ray, &ray.chosen);
		draw_wall(game, &ray, &ray.chosen);
		ray.angle -= ray.step;
		ray.number++;
	}
}
