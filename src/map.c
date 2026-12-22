/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 15:06:53 by kishino           #+#    #+#             */
/*   Updated: 2025/05/24 20:26:43 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

char	*get_map(int fd)
{
	char	chunk[1025];
	char	*buff;
	char	*tmp_buff;
	ssize_t	bytes;

	buff = ft_strdup("");
	bytes = 1;
	while (buff && bytes > 0)
	{
		ft_bzero(chunk, sizeof(chunk));
		bytes = read(fd, chunk, sizeof(chunk) - 1);
		if (bytes < 0 || ft_strlen(chunk) != (size_t)bytes)
			return (free(buff), ft_error("Error\nUnreadable or NUL byte\n"));
		tmp_buff = buff;
		buff = ft_strjoin(buff, chunk);
		free(tmp_buff);
	}
	if (!buff)
		return (ft_error("Error\nMemory allocation failed\n"));
	if (!*buff)
		return (free(buff), ft_error("Error\nEmpty map\n"));
	if (has_empty_line(buff))
		return (free(buff), ft_error("Error\nEmpty line in map\n"));
	return (buff);
}

void	*ft_free_map(t_data *data)
{
	int	i;

	if (!data || !data->map)
		return (NULL);
	i = 0;
	while (data->map[i] != NULL)
	{
		free(data->map[i]);
		i++;
	}
	free(data->map);
	data->map = NULL;
	return (NULL);
}

int	validate_map_structure(t_data *data)
{
	int	i;

	i = 1;
	if (!ft_check_format(data->map))
		return (0);
	data->width = ft_strlen(data->map[0]);
	if (!ft_check_line(data->map[0], data->content.wall))
		return (0);
	while (data->map[i])
	{
		if (!ft_check_col(data->map[i], data->content.wall, data)
			|| !ft_check_other(data->map[i], &(data->content)))
			return (0);
		i++;
	}
	data->height = i;
	return (ft_check_line(data->map[i - 1], data->content.wall));
}

char	**load_map(int fd, t_data *data)
{
	char	*raw_map;

	raw_map = get_map(fd);
	if (!raw_map)
		return (NULL);
	data->map = ft_split(raw_map, '\n');
	free(raw_map);
	if (!data->map)
		return (ft_error("Error\nMemory allocation failed\n"));
	if (!validate_map_structure(data))
		return (ft_free_map(data));
	ft_check_content(data);
	if (data->content.count_c == 0 || data->content.count_e != 1
		|| data->content.count_p != 1)
	{
		ft_free_map(data);
		return (ft_error(
				"Error\nExpected one P, one E and at least one C\n"));
	}
	if (!check_map_solvable(data))
	{
		ft_free_map(data);
		return (ft_error("Error\nMap is not solvable\n"));
	}
	return (data->map);
}

char	**map_core(char **str, t_data *data)
{
	int		fd;
	char	**map;

	data->map = NULL;
	if (ft_berchr(str[1], ".ber") == 0)
		return (ft_error("Error\nExpected a .ber map\n"));
	fd = open(str[1], O_RDONLY);
	if (fd < 0)
		return (ft_error("Error\nFailed to open file\n"));
	map = load_map(fd, data);
	close(fd);
	return (map);
}
