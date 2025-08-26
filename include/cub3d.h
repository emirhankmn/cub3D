#ifndef CUB3D_H
# define CUB3D_H

# define HEIGHT 800
# define WIDTH 800
# define SQUARE_SIZE 30
# define O_RDONLY        0x0000

# include "../include/libft/libft.h"

typedef struct s_map
{
	char	**map;
	int		width;
	int		height;
} t_map;

typedef struct s_vec2
{
	double	x;
	double	y;
}	t_vec2;

typedef struct s_check
{
	int no;
	int so;
	int we;
	int ea;
	int f;
	int c;
	int line_count;
}	t_check;

typedef struct s_img
{
	char	*name;
	void	*img;
	int		width;
	int		height;
	char	*canvas;
	int		endian;
	int		bits_per_pixel;
	int		line_length;
}t_img;

typedef struct s_player
{
	double	x;
	double	y;
	double	angle;
	int		is_w;
	int		is_a;
	int		is_s;
	int		is_d;
	int		is_l;
	int		is_r;
}t_player;

typedef struct s_data
{
	void			*mlx;
	void			*win;
	double			camerax;
	double			perp_wall_dist;
	int				lineheight;
	int				draw_start;
	int				draw_end;
	int				hit;
	int				side;
	int				floor;
	int		 		ceiling;
	double			wallx;
	double			textpos;
	int				text_x;
	int				text_y;
	double			stepa;
	t_img			bg;
	t_img			north;
	t_img			west;
	t_img			east;
	t_img			south;
	t_vec2			raydir;
	t_vec2			vmap;
	t_vec2			deltadist;
	t_vec2			dir;
	t_vec2			plane;
	t_vec2			step;
	t_vec2			sidedist;
	t_map			map;
	t_img			img;
	t_check			check;
	t_player		player;
	t_track_malloc *malloc;
	t_track_malloc *temp_malloc;
}	t_data;

// game_loop.c
int		game_loop(t_data *game);

// movment.c
void	movement(t_data *data);
int		key_down(int keycode, t_data *game);
int		key_up(int keycode, t_data *game);

void	put_pixel(t_data *data, int x, int y, int color);
//check
int		is_cub_control(char *map_name);
int		is_dir_control(char *map_name);
int		is_cell_enclosed(char **map, int i, int j);
int		contains_undefined_values(char **map);
int		check_no_floor(char **map);
int		is_cub_control(char *map_name);
int		is_dir_control(char *map_name);
int		parse_directions_from_map(char *map_name, t_data *data);
int		validate_split_length(char **split);
int		is_xpm_file(char *line);
int		is_valid_map_line(char *line);
void	initialize_check(t_check *check, t_data *data);

// texture/texture_init
void	texture_init(t_data *data);
void	err_print(char *str);
//ray_casting
void	initialize_ray_direction(t_data *data, int x);
void	set_step_and_side(t_data *data);
void	perform_dda(t_data *data);
void	calc_draw_params(t_data *g);
#endif
