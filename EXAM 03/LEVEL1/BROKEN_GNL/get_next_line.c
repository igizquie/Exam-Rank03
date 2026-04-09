#include "get_next_line.h"


char    *ft_strchr(const char *s, int c)
{
    int i;

    i = 0;
    while (s[i])
    {
        if (s[i] == (char)c)
            return ((char *)s + i);
        i++;
    }
    return (NULL);
}

size_t  ft_strlen(const char *s)
{
    size_t  i;

    i = 0;
    while (s[i])
        i++;
    return (i);
}

void    *ft_memcpy(void *dest, const void *src, size_t n)
{
    size_t  i;

    i = 0;
    while (i < n)
    {
        ((char *)dest)[i] = ((char *)src)[i];
        i++;
    }
    return (dest);
}

void    *ft_memmove(void *dest, const void *src, size_t len)
{
    size_t  i;

    i = 0;
    if (dest < src)
    {
        while (i < len)
        {
            ((char *)dest)[i] = ((char *)src)[i];
            i++;
        }
    }
    if (dest > src)
    {
        i = len;
        while (i > 0)
        {
            i--;//duda
            ((char *)dest)[i] = ((char *)src)[i];
        }
    }
    return (dest);
}

int str_append_mem(char **line, char *buf, size_t buf_size)
{
    size_t  line_size;
    char    *tmp;

    if (!*line)
        line_size = 0;
    else
        line_size = ft_strlen(*line);
    tmp = malloc(line_size + buf_size + 1);
    if (!tmp)
        return (0);
    if (*line)
        ft_memcpy(tmp, *line, line_size);
    ft_memcpy(tmp + line_size, buf, buf_size);
    tmp[line_size + buf_size] = '\0';
    free(*line);
    *line = tmp;
    return (1);
}

int str_append_str(char **line, char *buffer)
{
    size_t  len;

    len = ft_strlen(buffer);
    return (str_append_mem(line, buffer, len));
}

char    *get_next_line(int fd)
{
    static char    buf[BUFFER_SIZE + 1] = "";
    char    *line;
    char    *tmp;
    int     bytes_read;

    line = NULL;
    bytes_read = 0;
    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    while (1)
    {
        tmp = ft_strchr(buf, '\n');
        if (tmp)
        {
            if (!str_append_mem(&line, buf, tmp - buf + 1))
                return (free(line), NULL);
            ft_memmove(buf, tmp + 1, ft_strlen(tmp + 1) + 1);
            return (line);
        }
        if (buf[0])
        {
            if (!str_append_str(&line, buf))
                return (free(line), NULL);
            buf[0] = '\0';
        }
        bytes_read = read(fd, buf, BUFFER_SIZE);
        if (bytes_read < 0)
            return (free(line), NULL);
        if (bytes_read == 0)
        {
            if (line)
                return (line);
            free(line);
            return (NULL);
        }
        buf[bytes_read] = '\0';
    }
}

int main(int ac, char **av)
{
    int fd;
    char *line;

    if (ac != 2)
        return (1);
    fd = open(av[1], O_RDONLY);
    if (fd < 0)
        return (1);
    while (1)
    {
        line = get_next_line(0);
        if (!line)
            break;
        printf("Linea main : %s", line);
        free(line);
    }
    close(fd);
    return (0);
}
