#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

typedef struct s_city
{
	float	x;
	float	y;
}	City;

float	calculate_distance(City a, City b)
{
	float	dx;
	float	dy;

	dx = a.x - b.x;
	dy = a.y - b.y;
	return (sqrtf(dx * dx + dy * dy));
}

float	calculate_total_distance(City *cities, int *path, int n)
{
	float	total;
	int		i;

	total = 0.0f;
	i = 0;
	while (i < n - 1)
	{
		total += calculate_distance(cities[path[i]], cities[path[i + 1]]);
		i++;
	}
	total += calculate_distance(cities[path[n - 1]], cities[path[0]]);
	return (total);
}

void	swap(int *a, int *b)
{
	int	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	find_shortest_path(City *cities, int *path, int n, int pos, float *min_distance)
{
	int		i;
	float	current_distance;

	if (pos == n)
	{
		current_distance = calculate_total_distance(cities, path, n);
		if (current_distance < *min_distance)
			*min_distance = current_distance;
		return ;
	}
	i = pos;
	while (i < n)
	{
		swap(&path[pos], &path[i]);
		find_shortest_path(cities, path, n, pos + 1, min_distance);
		swap(&path[pos], &path[i]);
		i++;
	}
}

int	main(void)
{
	City	cities[12];
	int		path[12];
	int		n;
	int		i;
	float	min_distance;

	n = 0;
	while (n < 11 && fscanf(stdin, "%f, %f", &cities[n].x, &cities[n].y) == 2)
		n++;
	if (n < 2)
	{
		fprintf(stdout, "0.00\n");
		return (0);
	}
	i = 0;
	while (i < n)
	{
		path[i] = i;
		i++;
	}
	min_distance = FLT_MAX;
	find_shortest_path(cities, path, n, 1, &min_distance);
	fprintf(stdout, "%.2f\n", min_distance);
	return (0);
}