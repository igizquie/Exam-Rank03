#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 5
#endif

void    ft_filter(char *s, size_t size, char *set)
{
    size_t i;
    size_t j;
    size_t k;
    size_t len;

    i = 0;
    len = strlen(set);
    while (i < size)
    {
        j = 0;
        while (j < len && (i + j) < size && s[j + i] == set[j])
            j++;
        if (j == len)
        {
            k = 0;
            while (k < len)
            {
                printf("*");
                k++;
            }
            i += len;
        }
        else
        {
            printf("%c", s[i]);
            i++;
        }
    }
}


int main(int ac, char **av)
{
    char    buffer[BUFFER_SIZE];
    char    *newbuf;
    char    *res;
    ssize_t  bytes_read;
    size_t  i;
    size_t  total;

    if (ac != 2 || !av[1][0])
        return (1);
    total = 0;
    bytes_read = 0;
    res = NULL;
    while ((bytes_read = read(0, buffer, BUFFER_SIZE)) > 0)
    {
        newbuf = realloc(res, (size_t)bytes_read + total + 1);
        if (!newbuf)
        {
            free(res);
            perror("Error: ");
            return (1);
        }
        res = newbuf;
        i = 0;
        while (i < (size_t)bytes_read)
        {
            res[i + total] = buffer[i];
            i++;
        }
        total += (size_t)bytes_read;
        res[total] = '\0';
    }
    if (bytes_read < 0)
    {
        free(res);
        perror("Error: ");
        return (1);
    }
    if (!res)
        return (0);
    ft_filter(res, total, av[1]);
    free(res);
    return (0);
}

/*
- ac comprobacion y av0
- leer hasta terminar el input
- realloc para que quepa en res
- copia de buf a res despues de realloc
- actualizar buf antes de volver a leer
- filter
*/