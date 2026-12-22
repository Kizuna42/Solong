/*
** tests/fault_injection.sh から使うテスト用プログラム。
** malloc / free / read を差し替えてビルドし、指定した回の呼び出しだけを失敗させる。
**   fault_injection map <file>   マップを読み込む（受理 0、拒否 1）
**   fault_injection gnl <file>   get_next_line で最後まで読む（0）
** FAIL_MALLOC=n / FAIL_READ=n   n 回目の呼び出しを失敗させる
** 失敗させたときは "injected" を標準出力に書く。map で未解放の確保が残れば 3 を返す。
*/
#include "../includes/so_long.h"
#include <errno.h>
#include <stdio.h>

/* このファイルの中では本物の関数を呼ぶ */
#undef malloc
#undef free
#undef read
void	*malloc(size_t size);
void	free(void *ptr);
ssize_t	read(int fd, void *buf, size_t size);

static int	g_live;

static int	should_fail(const char *name, int count)
{
	char	*value;

	value = getenv(name);
	if (!value || atoi(value) != count)
		return (0);
	puts("injected");
	fflush(stdout);
	return (1);
}

void	*test_malloc(size_t size)
{
	static int	count;
	void		*ptr;

	if (should_fail("FAIL_MALLOC", ++count))
		return (NULL);
	ptr = malloc(size);
	if (ptr)
		g_live++;
	return (ptr);
}

void	test_free(void *ptr)
{
	if (ptr)
		g_live--;
	free(ptr);
}

/* FAIL_READ では、小さなマップでも途中で失敗させられるよう 8 バイトずつ返す */
ssize_t	test_read(int fd, void *buf, size_t size)
{
	static int	count;

	if (should_fail("FAIL_READ", ++count))
	{
		errno = EIO;
		return (-1);
	}
	if (getenv("FAIL_READ") && size > 8)
		size = 8;
	return (read(fd, buf, size));
}

/* set.c が参照するが、マップの読み込みでは呼ばれない */
void	*mlx_xpm_file_to_image(void *mlx, char *path, int *w, int *h)
{
	(void)mlx;
	(void)path;
	(void)w;
	(void)h;
	abort();
}

int	mlx_destroy_image(void *mlx, void *img)
{
	(void)mlx;
	(void)img;
	abort();
}

void	cleanup_exit(t_data *data, int status)
{
	(void)data;
	(void)status;
	abort();
}

static int	read_lines(char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (2);
	line = get_next_line(fd);
	while (line)
	{
		test_free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;
	int		status;

	if (argc != 3)
		return (2);
	if (!strcmp(argv[1], "gnl"))
		return (read_lines(argv[2]));
	ft_bzero(&data, sizeof(data));
	set_content(&data.content);
	status = (map_core(argv + 1, &data) == NULL);
	ft_free_map(&data);
	if (g_live != 0)
	{
		fprintf(stderr, "%d allocation(s) not freed\n", g_live);
		return (3);
	}
	return (status);
}
