NAME = cub3da

CC = cc
FLAGS = -Wall -Wextra -Werror -I include/ ###!
MLX = -Linclude/minilibx/ -lmlx -framework OpenGL -framework AppKit
LIBFT = include/libft/libft.a

SRC =	cub3d/main.c \
		cub3d/game_loop.c \
		cub3d/raycasting/ray_casting.c \
		cub3d/texture/texture_init.c \
		cub3d/movement.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	make -C include/libft/
	make -C include/minilibx/
	$(CC) $(FLAGS) $(OBJ) $(LIBFT) $(MLX) -o $(NAME)

clean:
	rm -f $(OBJ)
	make clean -C include/libft/
	make clean -C include/minilibx/

fclean: clean
	rm -f $(NAME)
	make fclean -C include/libft/

re: fclean all

.PHONY: all clean fclean re
