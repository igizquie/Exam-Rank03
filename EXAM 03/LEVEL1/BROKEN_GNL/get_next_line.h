#ifndef GNL
# define GNL


# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 40
# endif

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>

char    *get_next_line(int fd);


#endif