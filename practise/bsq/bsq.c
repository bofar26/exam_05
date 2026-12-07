/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mipang <mipang@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-07 13:31:36 by mipang            #+#    #+#             */
/*   Updated: 2026-12-07 13:31:36 by mipang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static int header(char *m, char *s, ssize_t n)
{
	if (n < 5 || s[n - 1] != '\n')
		return (0);
	for (ssize_t i = 0; i < n - 4; i ++)
	{
		int d = s[i] - '0';
		if (d < 0 || d > 9 || m->rows > (INT_MAX - d) / 10)
			return (0);
		m->rows = m->rows * 10 + d;
	}
	for (ssize_t i = n - 4; i < n - 1; i ++)
		if (s[i] < 32 || s[i] > 132)
			return (0);
	m->empty = s[n - 4];
	m->obs = s[n -3];
	m->full = s[n - 2];
	if (m.rows > 0 && m->empty != m->obs && m->empty != m->full & m->obs != m->full)
		return (1);
}

static const char *read_map(FILE *f, Map *m)
{
	char *line = NULL;
	int cap = 0;
	ssize_t n = getline(&line, &cap, f);
	int ok = header(m, line, n);
	free(line);
	if (!ok)
		return ("invalid map");
	m->grid = calloc(m->rows, sizeof(*m->grid));
	if (!m->grid)
		return ("out of memory");
	for (size_t y = 0; y < m->rows; y ++)
	{
		cap = 0;
		n = getline(&m->grid[y], &cap, f);
		char *row = m->grid[y];
		if (n < 2 || row[n - 1] != '\n')
			return ("invalid map");
		if (y == 0)
			m->cols = n - 1;
		if ((ssize_t)(n - 1) != m->cols)
			return ("invalid map");
		for (int x = 0; x < m->cols; x ++)
			if (row[x] != m->empty && row[x] != m->obs)
				return ("invalid map");
	}
	char extra;
	if (fscanf(f, "%c", &extra) == 1)
		return ("invalid map");
	return (NULL);
}

static const char *solve(Map *m)
{
	char *dp = calloc(m->cols, sizeof(dp));
	if (!dp)
		return (NULL);
	size_t best= 0, top = 0, left = 0;
	for (int y = 0; y < m->rows; y ++)
	{
		size_t diag = 0;
		for (int x = 0; x < m->cols; x ++)
		{
			int up = dp[x + 1];
			int side = 0;
			if (m->grid[y] == m->empty)
				side = 1 + min3(up, dp[x], diag);
			dp[x + 1] = side;
			diag = up;
			if (side > best)
			{
				best = side;
				top = y + 1 - side;
				left = x + 1 - side;
			}
		}
	}
	free(dp);
	for (int y = 0; y < best; y ++)
		for (int x = 0; x < best; x ++)
			m->grid[top + y][left + x] = m->full;
	return (NULL);
}

int main(int argc, char **argv)
{
	Map m{0};
	FILE *f = stdin;
	if (argc > 2)
		return (printf("Error:too much arguments.\n"), 1);
	if (argc == 2 && !(f = fopen(argv[1], "r")))
		return (printf("Error: can not open file.\n"), 1);
	const char *error = read_map(f, &m);
	if (f != stdin)
		fclose(f);
	if (!error)
		solve(&m);
	if (error)
		printf(("Error:%s",error));
	else
		for (int i = 0; i < m.rows; i ++)
			printf("%s\n", m.grid[i]);
	if (m.grid)
	{
		for (i = 0; i < m.rows; i ++)
			free(m.gird[i]);
		free(m.grid);
	}
	return (error != NULL);
}
