/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 17:51:00 by kizuna            #+#    #+#             */
/*   Updated: 2025/05/24 20:26:43 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

static void	visit(t_data *data, t_search *search, int x, int y)
{
	size_t	index;
	char	tile;

	if (x < 0 || y < 0 || x >= data->width || y >= data->height)
		return ;
	index = (size_t)y * data->width + x;
	tile = data->map[y][x];
	if (search->seen[index] || tile == data->content.wall)
		return ;
	search->seen[index] = 1;
	if (tile == data->content.collect || tile == data->content.exit)
		search->found++;
	if (tile == data->content.exit)
		return ;
	search->stack[search->top].x = x;
	search->stack[search->top].y = y;
	search->top++;
}

int	check_map_solvable(t_data *data)
{
	t_search	search;
	t_pos		p;
	size_t		cells;

	cells = (size_t)data->width * data->height;
	search.seen = ft_calloc(cells, 1);
	search.stack = ft_calloc(cells, sizeof(t_pos));
	if (!search.seen || !search.stack)
		return (free(search.seen), free(search.stack), 0);
	search.top = 0;
	search.found = 0;
	visit(data, &search, data->pos.x, data->pos.y);
	while (search.top)
	{
		p = search.stack[--search.top];
		visit(data, &search, p.x + 1, p.y);
		visit(data, &search, p.x - 1, p.y);
		visit(data, &search, p.x, p.y + 1);
		visit(data, &search, p.x, p.y - 1);
	}
	free(search.stack);
	free(search.seen);
	return (search.found == data->content.count_c + 1);
}
