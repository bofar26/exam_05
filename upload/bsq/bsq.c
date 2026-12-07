#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int rows;
    size_t cols;
    char empty, obstacle, full;
    char **grid;
} Map;

static int header(Map *m, char *s, ssize_t n)
{
    if (n < 5 || s[n - 1] != '\n')
        return 0;
    for (ssize_t i = 0; i < n - 4; i++) {
        int d = s[i] - '0';
        if (d < 0 || d > 9 || m->rows > (INT_MAX - d) / 10)
            return 0;
        m->rows = m->rows * 10 + d;
    }
    for (ssize_t i = n - 4; i < n - 1; i++)
        if (s[i] < 32 || s[i] > 126)
            return 0;
    m->empty = s[n - 4];
    m->obstacle = s[n - 3];
    m->full = s[n - 2];
    return m->rows > 0 && m->empty != m->obstacle
        && m->empty != m->full && m->obstacle != m->full;
}

static const char *read_map(FILE *f, Map *m)
{
    char *line = NULL;
    size_t cap = 0;
    ssize_t n = getline(&line, &cap, f);
    int ok = header(m, line, n);
    free(line);
    if (!ok)
        return "invalid map";
    m->grid = calloc(m->rows, sizeof *m->grid);
    if (!m->grid)
        return "out of memory";
    for (int y = 0; y < m->rows; y++) {
        cap = 0;
        n = getline(&m->grid[y], &cap, f);
        char *row = m->grid[y];
        if (n < 2 || row[n - 1] != '\n')
            return "invalid map";
        if (y == 0)
            m->cols = n - 1;
        if ((size_t)(n - 1) != m->cols)
            return "invalid map";
        row[n - 1] = '\0';
        for (size_t x = 0; x < m->cols; x++)
            if (row[x] != m->empty && row[x] != m->obstacle)
                return "invalid map";
    }
    char extra;
    if (fscanf(f, "%c", &extra) == 1)
        return "invalid map";
    return NULL;
}

static int min3(int a, int b, int c)
{
    if (b < a)
        a = b;
    return a < c ? a : c;
}

static const char *solve(Map *m)
{
    int *dp = calloc(m->cols + 1, sizeof *dp);
    if (!dp)
        return "out of memory";
    int best = 0, top = 0;
    size_t left = 0;
    for (int y = 0; y < m->rows; y++) {
        int diag = 0;
        for (size_t x = 0; x < m->cols; x++) {
            int up = dp[x + 1];
            int side = 0;
            if (m->grid[y][x] == m->empty)
                side = 1 + min3(up, dp[x], diag);
            dp[x + 1] = side;
            diag = up;
            if (side > best) {
                best = side;
                top = y + 1 - side;
                left = x + 1 - side;
            }
        }
    }
    free(dp);
    for (int y = 0; y < best; y++)
        for (int x = 0; x < best; x++)
            m->grid[top + y][left + x] = m->full;
    return NULL;
}

int main(int argc, char **argv)
{
    Map m = {0};
    FILE *f = stdin;
    if (argc > 2)
        return printf("Error: too many arguments\n"), 1;
    if (argc == 2 && !(f = fopen(argv[1], "r")))
        return printf("Error: cannot open file\n"), 1;
    const char *error = read_map(f, &m);
    if (f != stdin)
        fclose(f);
    if (!error)
        error = solve(&m);
    if (error)
        printf("Error: %s\n", error);
    else
        for (int y = 0; y < m.rows; y++)
            printf("%s\n", m.grid[y]);
    if (m.grid) {
        for (int y = 0; y < m.rows; y++)
            free(m.grid[y]);
        free(m.grid);
    }
    return error != NULL;
}
