#include <stdarg.h>
#include <stdio.h>
#include <ctype.h>

int match_space(FILE *f)
{
    int ch;

    while ((ch = fgetc(f)) != EOF)
    {
        if (!isspace((unsigned char)ch))
        {
            ungetc(ch, f);
            break;
        }
    }
    if (ferror(f))
        return (-1);
    return (1);
}

int match_char(FILE *f, char c)
{
    int ch;

    ch = fgetc(f);
    if (ch == c)
        return (1);
    if (ch != EOF)
        ungetc(ch, f);
    return (0);
}

int scan_char(FILE *f, va_list *ap)
{
    int ch;
    char *cp;

    cp = va_arg(*ap, char *);
    ch = fgetc(f);
    if (ch == EOF)
        return (-1);
    *cp = (char)ch;
    return (1);
}

int scan_int(FILE *f, va_list *ap)
{
    int ch;
    int *ip;
    int value;
    int sign;

    ip = va_arg(*ap, int *);
    value = 0;
    sign = 1;
    ch = fgetc(f);
    if (ch == EOF)
        return (-1);
    if (ch == '-')
    {
        sign = -1;
        ch = fgetc(f);
    }
    else if (ch == '+')
        ch = fgetc(f);
    if (!isdigit((unsigned char)ch))
    {
        if (ch != EOF)
            ungetc(ch, f);
        return (-1);
    }
    while (isdigit((unsigned char)ch))
    {
        value = value * 10 + (ch - '0');
        ch = fgetc(f);
    }
    if (ch != EOF)
        ungetc(ch, f);
    *ip = value * sign;
    return (1);
}

int scan_string(FILE *f, va_list *ap)
{
    char *str;
    int ch;
    int i;

    i = 0;
    str = va_arg(*ap, char *);
    ch = fgetc(f);
    if (ch == EOF)
        return (-1);
    while (ch != EOF && !isspace((unsigned char)ch))
    {
        str[i] = (char)ch;
        i++;
        ch = fgetc(f);
    }
    str[i] = '\0';
    if (ch != EOF)
        ungetc(ch, f);
    return (1);
}

int match_conv(FILE *f, const char **format, va_list *ap)
{
    switch (**format)
    {
        case 'c':
            return (scan_char(f, ap));
        case 'd':
            if (match_space(f) == -1)
                return (-1);
            return (scan_int(f, ap));
        case 's':
            if (match_space(f) == -1)
                return (-1);
            return (scan_string(f, ap));
        default:
            return (-1);
    }
}

int ft_vfscanf(FILE *f, const char *format, va_list ap)
{
    int nconv;
    int c;
    int ret;

    nconv = 0;
    c = fgetc(f);
    if (c == EOF)
        return (EOF);
    ungetc(c, f);
    while (*format)
    {
        if (*format == '%')
        {
            format++;
            ret = match_conv(f, &format, &ap);
            if (ret != 1)
                break;
            nconv++;
        }
        else if (isspace((unsigned char)*format))
        {
            if (match_space(f) == -1)
                break;
        }
        else if (match_char(f, *format) != 1)
            break;
        format++;
    }
    if (ferror(f))
        return (EOF);
    return (nconv);
}

int ft_scanf(const char *format, ...)
{
    va_list ap;
    int ret;

    va_start(ap, format);
    ret = ft_vfscanf(stdin, format, ap);
    va_end(ap);
    return (ret);
}

int main(void)
{
    char c[100];
    int n;
    int ret;

    n = -9;
    ret = ft_scanf("%s %d", c, &n);
    printf("ret = %d\n", ret);
    printf("c = %s\n", c);
    printf("n = %d\n", n);
    return (0);
}