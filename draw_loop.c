/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:42:13 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/06 15:32:18 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	draw_floor_and_seeling(t_game *game)
{
	int	y;
	int	x;
	int	color;

	y = 0;
	while (y < HEIGHT)
	{
		if (y < HEIGHT / 2)
			color = rgb_to_int(game->ceiling_colr);
		else
			color = rgb_to_int(game->floor_colr);
		x = 0;
		while (x < WIDTH)
			put_pixel(&game->image, y, x++, color);
		y++;
	}
}

int	draw_loop(t_game *game)
{
	draw_floor_and_seeling(game);
	move_player(&game->player, game->map.map);
	cast_rays(game, &game->player, &game->map);
	mlx_put_image_to_window(game->mlx, game->window, game->image.img, 0, 0);
	return (0);
}
