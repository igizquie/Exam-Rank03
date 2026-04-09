#include <stdlib.h>
#include <stdio.h>

int issafe(int *pos, int col, int row)
{
    int prev_col;
    int prev_row;

    prev_col = 0;
    while (prev_col < col)
    {
        prev_row = pos[prev_col];
        if (prev_row == row || prev_row + prev_col == row + col
        || prev_row - prev_col == row - col)
            return (0);
        prev_col++;
    }
    return (1);
}
void    print_solution(int *pos, int n)
{
    int i = 0;
    while (i < n)
    {
        if (i > 0)
            fprintf(stdout, " ");
        fprintf(stdout, "%d", pos[i]);
        i++;
    }
     fprintf(stdout, "\n");
}

void solve(int *pos, int col, int n)
{
    int row;
    
    if (n == col)
    {
        print_solution(pos, n);
        return ;
    }
    row = 0;
    while (row < n)
    {
        if (issafe(pos, col, row))
        {
            pos[col] = row;
            solve(pos, col + 1, row);
        }
        row++;
    }
}

int main(int ac, char **av)
{
    int n;
    int *pos;
    if (ac != 2 || av[1][0] == '-')
        return (1);
    n = atoi(av[1]);
    if (n <= 0)
        return (1);
    pos = malloc(sizeof(int) * n);
    if (!pos)
        return (1);
    solve(pos, 0, n);
    free(pos);
    return (0);
}
