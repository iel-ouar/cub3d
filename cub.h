/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:44:46 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/06 11:52:38 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB_H
# define CUB_H

// shared libraries headers
# include "parsing/parsing.h"
# include <limits.h>
# include <math.h>
# include <mlx.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

// math macros
# define EPS 1e-9
# define FOV 60.0
# define DEG 57.2958

//  window config
# define WIDTH 1024.0
# define HEIGHT 600.0
# define BLOCK 64.0

// keycodes
# define W 119
# define A 97
# define S 115
# define D 100
# define L 65361
# define R 65363
# define ESC 65307

// horizontal wall struct
typedef struct s_hor
{
	double		y;
	double		x;
	double		hyp;
	double		jump;
	double		dis;
	t_image		*image;
}				t_hor;

// verticall wal struct
typedef struct t_ver
{
	double		y;
	double		x;
	double		hyp;
	double		jump;
	double		dis;
	t_image		*image;
}				t_ver;

// chosen data struct (data from shortest distance)
typedef struct s_chosen
{
	double		y;
	double		x;
	char		axis;
	double		distance;
	t_image		*image;
}				t_chosen;

// ray struct
typedef struct s_ray
{
	double		angle;
	int			number;
	double		step;
	t_hor		hor;
	t_ver		ver;
	t_textures	*textures;
	t_chosen	chosen;
	double		_cos;
	double		_sin;
}				t_ray;

void			ft_bzero(void *s, size_t n);
void			manage_mlx_loops_and_hooks(t_game *game);
int				key_press(int keycode, t_game *game);
int				key_release(int keycode, t_btn *btn);
int				draw_loop(t_game *game);
bool			check_pressing(t_btn *btn);
void			move_player(t_player *player, char **map);
void			db_draw_map_and_player(t_game *game);
void			draw_line(t_game *game, double angle, int distance, int color);
void			cast_rays(t_game *game, t_player *player, t_map *map);
void			init_ray_struct(t_ray *ray, t_game *game, t_player *player,
					bool first_time);
double			circular_value(double v1, double v2);
bool			is_wall(double y, double x, t_map *map);
void			draw_block(t_game *game, int y, int x, int color);
int				get_pixel(t_image *image, int y, int x);
void			put_pixel(t_image *image, int y, int x, int color);
void			draw_wall(t_game *game, t_ray *ray, t_chosen *chosen);
int				rgb_to_int(int *colors);

#endif