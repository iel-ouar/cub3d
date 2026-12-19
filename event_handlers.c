/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   event_handlers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sdriouec <sdriouec@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:42:36 by sdriouec          #+#    #+#             */
/*   Updated: 2025/11/03 15:46:35 by sdriouec         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

int	key_press(int keycode, t_game *game)
{
	if (keycode == W)
		game->player.btn.btn_w = true;
	else if (keycode == A)
		game->player.btn.btn_a = true;
	else if (keycode == S)
		game->player.btn.btn_s = true;
	else if (keycode == D)
		game->player.btn.btn_d = true;
	else if (keycode == L)
		game->player.btn.btn_l = true;
	else if (keycode == R)
		game->player.btn.btn_r = true;
	else if (keycode == ESC)
		close_game(game);
	return (0);
}

int	key_release(int keycode, t_btn *btn)
{
	if (keycode == W)
		btn->btn_w = false;
	else if (keycode == A)
		btn->btn_a = false;
	else if (keycode == S)
		btn->btn_s = false;
	else if (keycode == D)
		btn->btn_d = false;
	else if (keycode == L)
		btn->btn_l = false;
	else if (keycode == R)
		btn->btn_r = false;
	return (0);
}

bool	check_pressing(t_btn *btn)
{
	if (btn->btn_w || btn->btn_a || btn->btn_s || btn->btn_d || btn->btn_l
		|| btn->btn_r)
		return (true);
	return (false);
}
