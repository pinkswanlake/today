#include "bsq_final.h"

static void	free_map(t_bsq *b)
{
	int	i;

	i = 0;
	if (!b->grid)
		return ;
	while (i < b->h)
		free(b->grid[i++]);
	free(b->grid);
	b->grid = NULL;
}

static int	load_header(FILE *f, t_bsq *b)
{
	if (fscanf(f, "%d %c %c %c\n", &b->n, &b->e, &b->o, &b->f) != 4)
		return (1);
	if (b->n <= 0 || b->e == b->o || b->o == b->f || b->e == b->f)
		return (1);
	return (0);
}

static int	load_map(FILE *f, t_bsq *b)
{
	char	*line;
	size_t	len;
	int		read;
	int		i;
	int		j;

	b->h = b->n;
	b->grid = (char **)malloc((b->h + 1) * sizeof(char *));
	if (!b->grid)
		return (1);
	i = 0;
	while (i <= b->h)
		b->grid[i++] = NULL;
	line = NULL;
	len = 0;
	i = 0;
	while (i < b->h)
	{
		read = getline(&line, &len, f);
		if (read == -1 || line[read - 1] != '\n')
		{ free(line); free_map(b); return (1); }
		line[--read] = '\0';
		if (i == 0)
			b->w = read;
		else if (b->w != read)
		{ free(line); free_map(b); return (1); }
		b->grid[i] = (char *)malloc((b->w + 1) * sizeof(char));
		if (!b->grid[i])
		{ free(line); free_map(b); return (1); }
		j = 0;
		while (j < b->w)
		{
			if (line[j] != b->e && line[j] != b->o)
			{ free(line); free_map(b); return (1); }
			b->grid[i][j] = line[j];
			j++;
		}
		b->grid[i][b->w] = '\0';
		i++;
	}
	free(line);
	return (0);
}

static int	min3(int a, int b, int c)
{
	if (b < a) a = b;
	if (c < a) a = c;
	return (a);
}

static void	find_square(t_bsq *b)
{
	int	dp[b->h][b->w];
	int	i;
	int	j;
	int	v;

	b->sq_size = 0;
	i = 0;
	while (i < b->h)
	{
		j = 0;
		while (j < b->w)
		{
			if (b->grid[i][j] == b->o)
				dp[i][j] = 0;
			else if (i == 0 || j == 0)
				dp[i][j] = 1;
			else
				dp[i][j] = min3(dp[i][j-1], dp[i-1][j-1], dp[i-1][j]) + 1;
			v = dp[i][j];
			if (v > b->sq_size)
			{
				b->sq_size = v;
				b->sq_i = i - v + 1;
				b->sq_j = j - v + 1;
			}
			j++;
		}
		i++;
	}
}

static void	print_map(t_bsq *b)
{
	int	i;
	int	j;

	i = b->sq_i;
	while (i < b->sq_i + b->sq_size)
	{
		j = b->sq_j;
		while (j < b->sq_j + b->sq_size)
			b->grid[i][j++] = b->f;
		i++;
	}
	i = 0;
	while (i < b->h)
	{
		fputs(b->grid[i], stdout);
		fprintf(stdout, "\n");
		i++;
	}
}

int	execute_bsq(FILE *f)
{
	t_bsq	b;

	b.grid = NULL;
	if (load_header(f, &b) != 0)
		return (1);
	if (load_map(f, &b) != 0)
		return (1);
	find_square(&b);
	print_map(&b);
	free_map(&b);
	return (0);
}

int	process_file(char *filename)
{
	FILE	*f;
	int		ret;

	f = fopen(filename, "r");
	if (!f)
		return (1);
	ret = execute_bsq(f);
	fclose(f);
	return (ret);
}
