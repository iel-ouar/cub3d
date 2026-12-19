/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   drawings.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:42:28 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/06 13:55:02 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	draw_block(t_game *game, int y, int x, int color)
{
	int	j;
	int	i;

	j = 0;
	while (j < BLOCK)
	{
		i = 0;
		while (i < BLOCK)
		{
			put_pixel(&game->image, BLOCK * y + j, BLOCK * x + i, color);
			i++;
		}
		j++;
	}
}

void	db_draw_map_and_player(t_game *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map.map[y])
	{
		x = 0;
		while (game->map.map[y][x])
		{
			if (game->map.map[y][x] == '1')
				draw_block(game, y, x, 0xFFFFFF);
			x++;
		}
		y++;
	}
	draw_line(game, game->player.angle, 10, 0xFF00FF);
}

void	draw_line(t_game *game, double angle, int distance, int color)
{
	int	i;

	i = 0;
	while (i < distance)
	{
		put_pixel(&game->image, game->player.y - sin(angle / DEG) * i,
			game->player.x + cos(angle / DEG) * i, color);
		i++;
	}
}

void	draw_slice(t_game *game, t_ray *ray, double wall_start,
		double wall_height)
{
	int (start_y), (end_y), (wall_y), (color);
	double (texture_y), (texture_x), (tex_off_y);
	if (ray->chosen.axis == 'v')
		texture_x = fmod(ray->chosen.y, BLOCK) / BLOCK;
	else
		texture_x = fmod(ray->chosen.x, BLOCK) / BLOCK;
	if (ray->chosen.image->side == 'S' || ray->chosen.image->side == 'W')
		texture_x = 1.0 - texture_x;
	texture_x *= ray->chosen.image->width;
	tex_off_y = ray->chosen.image->height / wall_height;
	start_y = (int)fmax(0, wall_start);
	end_y = (int)fmin(HEIGHT, wall_start + wall_height);
	texture_y = (start_y - wall_start) * tex_off_y;
	wall_y = start_y;
	while (wall_y < end_y)
	{
		if ((int)texture_y >= 0 && (int)texture_y < ray->chosen.image->height)
		{
			color = get_pixel(ray->chosen.image, texture_y, texture_x);
			put_pixel(&game->image, wall_y, ray->number, color);
		}
		texture_y += tex_off_y;
		wall_y++;
	}
}

void	draw_wall(t_game *game, t_ray *ray, t_chosen *chosen)
{
	double (corrected_dist), (dist_plane), (wall_height), (wall_start);
	corrected_dist = chosen->distance * cos((ray->angle - game->player.angle)
			/ DEG);
	dist_plane = (WIDTH / 2.0) / tan((FOV / 2.0) / DEG);
	wall_height = (BLOCK * dist_plane) / corrected_dist;
	wall_start = (HEIGHT - wall_height) / 2.0;
	draw_slice(game, ray, wall_start, wall_height);
}
