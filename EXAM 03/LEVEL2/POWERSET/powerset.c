#include <stdio.h>
#include <stdlib.h>

typedef struct s_data
{
    int *set;
    int *sub;
    int size;
    int target;
    int found;
}   t_data;

void    print_subset(int *sub, int len)
{
    int i = 0;
    while (i < len)
    {
        if (i > 0)
            printf(" ");
        printf("%d", sub[i]);
        i++;
    }
    printf("\n");
}

void    backtrack(t_data *d, int index, int len, int sum)
{
    if (index == d->size)
    {
        if (sum == d->target)
        {
            print_subset(d->sub, len);
            d->found = 1;
        }
        return ;
    }
    backtrack(d, index + 1, len, sum);
    d->sub[len] = d->set[index];
    backtrack(d, index + 1, len + 1, sum + d->sub[len]);
}

int main(int ac, char **av)
{
    t_data  d;
    int     i;

    i = 0;
    if (ac < 2)
    {
        printf("\n");
        return (0);
    }
    d.target = atoi(av[1]);
    d.size = ac - 2;
    d.set = malloc(sizeof(int) * d.size);
    d.sub = malloc(sizeof(int) * d.size);
    
    if (!d.set || !d.sub)
    {
        printf("\n");
        return (0);
    }
    d.found = 0;
    while (i < d.size)
    {
        d.set[i] = atoi(av[i + 2]);
        i++;
    }
    backtrack(&d, 0, 0, 0);
    if (!d.found)
        printf("\n");
    free(d.sub);
    free(d.set);
    return (0);
}