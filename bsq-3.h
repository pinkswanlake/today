#ifndef BSQ_H
# define BSQ_H

# include <stdio.h>
# include <stdlib.h>

typedef struct s_bsq
{
	int		n;
	char	e;
	char	o;
	char	f;
	char	**grid;
	int		h;
	int		w;
	int		sq_size;
	int		sq_i;
	int		sq_j;
}	t_bsq;

int	execute_bsq(FILE *file);
int	process_file(char *filename);

#endif
