# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/21 15:39:19 by kishino           #+#    #+#              #
#    Updated: 2025/05/24 20:26:43 by kizuna           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= so_long

CC			= cc
# MiniLibX のコールバック型 int (*)() は C23 では int (*)(void) と解釈されるため、
# C23 がデフォルトの GCC 15 以降でもビルドできるよう規格を固定する
CFLAGS		= -Wall -Wextra -Werror -std=gnu17 -I$(INC_DIR)

LIBFT_PATH	= ./libft/
LIBFT_FILE	= libft.a
LIBFT_LIB	= $(addprefix $(LIBFT_PATH), $(LIBFT_FILE))

MLX_PATH	= ./minilibx-linux/
MLX_FILE	= libmlx.a
MLX_LIB		= $(addprefix $(MLX_PATH), $(MLX_FILE))
MLX_FLAGS	= -lX11 -lXext

SRC_DIR		= ./src/
INC_DIR		= ./includes/

SRC_FILES	= map.c \
			map_checker.c \
			render.c \
			render_mouv.c \
			set.c \
			texture.c \
			utils.c \
			flood_fill.c \
			cleanup.c

SRC		= $(addprefix $(SRC_DIR), $(SRC_FILES))
OBJ		= $(SRC:.c=.o)

HEADER	= $(INC_DIR)so_long.h $(wildcard $(MLX_PATH)mlx.h)

all: $(NAME)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT_LIB): $(wildcard $(LIBFT_PATH)src*/*/*.c) $(LIBFT_PATH)libft.h
	@$(MAKE) -C $(LIBFT_PATH)

$(MLX_LIB): $(wildcard $(MLX_PATH)mlx*.c $(MLX_PATH)mlx*.h)
	@test -f $(MLX_PATH)mlx.h || { echo "Missing minilibx-linux (see README.md)"; exit 1; }
	@if test -f $@; then $(MAKE) clean -sC $(MLX_PATH) && test ! -f $@; fi
	@$(MAKE) -sC $(MLX_PATH) CC="$(CC) -std=gnu17"
	@test -s $@

$(NAME): $(LIBFT_LIB) $(MLX_LIB) $(OBJ)
	$(CC) $(OBJ) $(LIBFT_LIB) $(MLX_LIB) $(MLX_FLAGS) -o $(NAME)

clean:
	@if test -f $(MLX_PATH)Makefile; then $(MAKE) clean -sC $(MLX_PATH); fi
	@make clean -sC $(LIBFT_PATH)
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)
	@make fclean -C $(LIBFT_PATH)

re: fclean
	@$(MAKE) all

.PHONY: all clean fclean re
