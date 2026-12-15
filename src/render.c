/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 15:06:35 by kishino           #+#    #+#             */
/*   Updated: 2025/05/24 17:33:23 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	*tile_image(t_data *data, char tile)
{
	if (tile == data->content.wall)
		return (data->img.img_wall);
	if (tile == data->content.collect)
		return (data->img.img_collect);
	if (tile == data->content.player)
		return (data->img.img_player);
	if (tile == data->content.exit && data->content.count_c)
		return (data->img.img_exit);
	if (tile == data->content.exit)
		return (data->img.img_open);
	return (data->img.img_floor);
}

static int	offset(int pos, int size, int view)
{
	if (pos < view / 2)
		return (0);
	if (pos - view / 2 > size - view)
		return (size - view);
	return (pos - view / 2);
}

static void	show_status(t_data *data)
{
	int		y;
	char	*left;
	char	*moves;

	y = data->view.y * TILE + 25;
	moves = ft_itoa(data->count);
	left = ft_itoa(data->content.count_c);
	mlx_string_put(data->mlx_ptr, data->mlx_win, 10, y, 0xA3D6FA, "MOVES");
	if (moves)
		mlx_string_put(data->mlx_ptr, data->mlx_win, 48, y, 0xFFFFFF, moves);
	if (!data->content.count_c)
		mlx_string_put(data->mlx_ptr, data->mlx_win, 112, y, 0x68FAD9,
			"EXIT OPEN");
	else if (left)
	{
		mlx_string_put(data->mlx_ptr, data->mlx_win, 112, y, 0xFFCE75, "LEFT");
		mlx_string_put(data->mlx_ptr, data->mlx_win, 144, y, 0xFFE89A, left);
	}
	if (data->view.x >= 6)
		mlx_string_put(data->mlx_ptr, data->mlx_win, data->view.x * TILE - 160,
			y, 0xA3D6FA, "WASD / ARROWS   ESC QUIT");
	free(left);
	free(moves);
}

int	render(void *param)
{
	t_data	*data;
	t_pos	base;
	int		x;
	int		y;
	void	*image;

	data = param;
	base.x = offset(data->pos.x, data->width, data->view.x);
	base.y = offset(data->pos.y, data->height, data->view.y);
	x = -1;
	while (++x < data->view.x)
	{
		y = -1;
		while (++y < data->view.y)
		{
			image = tile_image(data, data->map[y + base.y][x + base.x]);
			mlx_put_image_to_window(data->mlx_ptr, data->mlx_win, image,
				x * TILE, y * TILE);
		}
		mlx_put_image_to_window(data->mlx_ptr, data->mlx_win,
			data->img.img_bar, x * TILE, y * TILE);
	}
	show_status(data);
	return (0);
}

void	core_render(t_data *data)
{
	int	w;
	int	h;

	mlx_get_screen_size(data->mlx_ptr, &w, &h);
	data->view.x = (w - 32) / TILE;
	data->view.y = (h - BAR - 72) / TILE;
	if (data->view.x > data->width)
		data->view.x = data->width;
	if (data->view.y > data->height)
		data->view.y = data->height;
	if (data->view.x >= 3 && data->view.y >= 3)
		data->mlx_win = mlx_new_window(data->mlx_ptr, data->view.x * TILE,
				data->view.y * TILE + BAR, "So_long | Lantern Keep");
	if (!data->mlx_win)
	{
		ft_error("Error\nCannot create window. Check screen size.\n");
		cleanup_exit(data, 1);
	}
	render(data);
	mlx_expose_hook(data->mlx_win, &render, data);
	mlx_hook(data->mlx_win, KeyPress, KeyPressMask, &key_press, data);
	mlx_hook(data->mlx_win, 17, 0, &end, data);
	mlx_loop(data->mlx_ptr);
	end(data);
}
