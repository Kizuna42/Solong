/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kishino <kishino@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 15:06:29 by kishino           #+#    #+#             */
/*   Updated: 2025/05/21 18:41:40 by kishino          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

void	set_content(t_cnt *content)
{
	content->exit = 'E';
	content->player = 'P';
	content->wall = '1';
	content->space = '0';
	content->collect = 'C';
	content->count_p = 0;
	content->count_e = 0;
	content->count_c = 0;
}

static void	*load_xpm(t_data *data, char *path, int height)
{
	void	*image;
	int		w;
	int		h;

	image = mlx_xpm_file_to_image(data->mlx_ptr, path, &w, &h);
	if (!image || w != TILE || h != height)
	{
		if (image)
			mlx_destroy_image(data->mlx_ptr, image);
		ft_error("Error\nMissing or invalid tile: ");
		ft_error(path);
		ft_error("\n");
		cleanup_exit(data, 1);
	}
	return (image);
}

void	set_img(t_data *data)
{
	data->img.img_wall = load_xpm(data, "textures/stone.xpm", TILE);
	data->img.img_floor = load_xpm(data, "textures/slate.xpm", TILE);
	data->img.img_exit = load_xpm(data, "textures/seal.xpm", TILE);
	data->img.img_open = load_xpm(data, "textures/portal.xpm", TILE);
	data->img.img_collect = load_xpm(data, "textures/spark.xpm", TILE);
	data->img.img_player = load_xpm(data, "textures/keeper.xpm", TILE);
	data->img.img_bar = load_xpm(data, "textures/ribbon.xpm", BAR);
}
