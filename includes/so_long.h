/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 22:41:21 by kishino           #+#    #+#             */
/*   Updated: 2025/05/24 20:25:58 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <X11/keysym.h>
# include <X11/X.h>
# include <fcntl.h>

# define TILE 64
# define BAR 40

char	*get_next_line(int fd);

typedef struct img_s
{
	void	*img_floor;
	void	*img_player;
	void	*img_exit;
	void	*img_wall;
	void	*img_collect;
	void	*img_open;
	void	*img_bar;
}				t_img;

typedef struct cnt_s
{
	char	exit;
	char	collect;
	char	player;
	char	wall;
	char	space;
	int		count_p;
	int		count_e;
	int		count_c;
}				t_cnt;

typedef struct pos_s
{
	int		x;
	int		y;
}				t_pos;

typedef struct search_s
{
	t_pos	*stack;
	char	*seen;
	size_t	top;
	int		found;
}				t_search;

typedef struct data_s
{
	void	*mlx_ptr;
	void	*mlx_win;
	int		width;
	int		height;
	char	**map;
	t_cnt	content;
	t_img	img;
	t_pos	pos;
	int		count;
	t_pos	view;
}				t_data;

int		ft_berchr(char *str, char *cmp);
void	*ft_error(char *str);
void	print_count(char *before, int count, char *after);
int		has_empty_line(char *raw);
char	*get_map(int fd);
char	**map_core(char **str, t_data *data);
char	**load_map(int fd, t_data *data);
int		validate_map_structure(t_data *data);
void	*ft_free_map(t_data *data);
int		ft_check_col(char *map_line, char col, t_data *data);
int		ft_check_line(char *map_line, char wall);
int		ft_check_other(char *map_line, t_cnt *content);
void	ft_check_content(t_data *data);
int		ft_check_format(char **map);
void	set_img(t_data *data);
void	set_content(t_cnt *content);
void	core_render(t_data *data);
int		render(void *param);
int		move_player(t_data *data, int dx, int dy);
int		key_press(int keysym, t_data *data);
int		end(t_data *data);
void	cleanup_exit(t_data *data, int status);
int		check_map_solvable(t_data *data);

#endif
