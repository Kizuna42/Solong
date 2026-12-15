/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 15:06:23 by kishino           #+#    #+#             */
/*   Updated: 2025/05/24 17:33:23 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	end(t_data *data)
{
	cleanup_exit(data, 0);
	return (0);
}

int	key_press(int keysym, t_data *data)
{
	if (keysym == XK_Escape)
		return (end(data));
	if (keysym == XK_w || keysym == XK_Up)
		return (move_player(data, 0, -1));
	if (keysym == XK_d || keysym == XK_Right)
		return (move_player(data, 1, 0));
	if (keysym == XK_a || keysym == XK_Left)
		return (move_player(data, -1, 0));
	if (keysym == XK_s || keysym == XK_Down)
		return (move_player(data, 0, 1));
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		ft_error("Error\nUsage: ./so_long map/lantern.ber\n");
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	set_content(&(data.content));
	if (map_core(argv, &data) == NULL)
		return (1);
	data.mlx_ptr = mlx_init();
	if (data.mlx_ptr == NULL)
	{
		ft_free_map(&data);
		ft_error("Error\nCannot open X11 display. Check DISPLAY.\n");
		return (1);
	}
	set_img(&data);
	core_render(&data);
	return (0);
}
