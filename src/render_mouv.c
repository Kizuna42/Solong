/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_mouv.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kishino <kishino@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 15:06:42 by kishino           #+#    #+#             */
/*   Updated: 2025/05/24 18:09:17 by kishino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	move_player(t_data *data, int dx, int dy)
{
	char	tile;

	tile = data->map[data->pos.y + dy][data->pos.x + dx];
	if (tile == data->content.wall)
		return (0);
	if (tile == data->content.exit && data->content.count_c)
		return (0);
	data->count++;
	print_count("count: ", data->count, "\n");
	if (tile == data->content.exit)
	{
		print_count("Congratulations! You won in ", data->count, " moves!\n");
		return (end(data));
	}
	if (tile == data->content.collect)
		data->content.count_c--;
	data->map[data->pos.y][data->pos.x] = data->content.space;
	data->pos.x += dx;
	data->pos.y += dy;
	data->map[data->pos.y][data->pos.x] = data->content.player;
	return (render(data));
}
