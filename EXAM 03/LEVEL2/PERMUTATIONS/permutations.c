#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>


int ft_strlen(char *s)
{
    int i = 0;
    while (s[i])
        i++;
    return (i);
}

int ft_isalpha(int c)
{
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
}

int ft_strchr(const char *str, char c)
{
    int i = 0;
    while (str[i])
    {
        if (str[i] == c)
            return (1);
        i++;
    }
    return (0);
}

void    ft_swap(char *a, char *b)
{
    char tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

char    *order(char *str)
{
    int i = 0;
    while (str[i] && str[i + 1])
    {
        if (str[i] > str[i + 1])
        {
            ft_swap(&str[i], &str[i + 1]);
            i = 0;
        }
        else
            i++;
    }
    return (str);
}


void    generate_permutation(char *res, char *source, int pos)
{
    int source_len = ft_strlen(source);
    int i;
    
    if (pos == source_len)
    {
        puts(res);
        return ;
    }
    i = 0;
    while (i < source_len)
    {
        if (!ft_strchr(res, source[i]))
        {
            res[pos] = source[i];
            generate_permutation(res, source, pos + 1);
            res[pos] = '\0';
        }
        i++;
    }
}

int main(int ac, char **av)
{
    if (ac != 2)
        return (1);
    if (!av[1] || av[1][1] == ' ' || !av[1][0])
        return (1);
    char    *res;
    int     pos = 0;
    char    *source;
    int     i = 0;
    int     len;
   
    while (av[1][i])
    {
        if (!ft_isalpha(av[1][i]))
            return (1);
        i++;    
    }
    len = ft_strlen(av[1]);
    res = calloc(len + 1, 1);
    if (!res)
        return (1);
    source = order(av[1]);
    generate_permutation(res, source, pos);
    free(res);
    return (0);
}