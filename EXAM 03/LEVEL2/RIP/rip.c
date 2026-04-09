#include <unistd.h>
#include <stdio.h>

int ft_strlen(char *str)
{
    int i = 0;
    while (str[i])
        i++;
    return (i);
}

int is_balanced(char *str)
{
    int balanced = 0;
    int i = 0;

    while (str[i])
    {
        if (str[i] == '(')
            balanced++;
        else if (str[i] == ')')
        {
            balanced--;
            if (balanced < 0)
                return (0);
        }
        i++;
    }
    return (balanced == 0);
}

void    find_min_removal(char *str, int *min_removal, int index, int current_removal)
{
    if (current_removal > *min_removal)
        return ;
    if (is_balanced(str))
    {
        if (current_removal < *min_removal)
            *min_removal = current_removal;
        return ;
    }
    int i = index;
    while(str[i])
    {
        if (str[i] == '(' || str[i] == ')')
        {
            char saved = str[i];
            str[i] = ' ';
            find_min_removal(str, min_removal, i + 1, current_removal + 1);
            str[i] = saved;
        }
        i++;
    }
}

void    generate_solutions(char *str, int min_removal, int index, int current_removal)
{
    if (current_removal > min_removal)
        return ;
    if (is_balanced(str) && current_removal == min_removal)
    {
        puts(str);
        return ;
    }
    int i = index;
    while(str[i])
    {
        if (str[i] == '(' || str[i] == ')')
        {
            char saved = str[i];
            str[i] = ' ';
            generate_solutions(str, min_removal, i + 1, current_removal + 1);
            str[i] = saved;
        }
        i++;
    }
}

int main(int ac, char **av)
{
    int min_removal;
    int current_removal = 0;
    int index = 0;
    int i = 0;
    while (av[1][i])
    {
        if (av[1][i] != '(' && av[1][i] != ')')
            return (1);
        i++;
    }
    min_removal = ft_strlen(av[1]);
    find_min_removal(av[1], &min_removal, 0, 0);
    generate_solutions(av[1], min_removal, 0, 0);
    return (0);
}