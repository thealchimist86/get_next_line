#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 42
#endif

#define TRUE 1
#define FALSE 0

#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
char *get_next_line(int fd);
int where_is_line(char *buff);
int have_line(char *buff, int len_buff);
size_t ft_strlcat(char *dest, const char *src, size_t size);
char *ft_strncpy(char *dest, const char *src, size_t n);
char *ft_strdup(const char *s);
int ft_strlen(const char *str);
void *ft_memcpy(void *dest, const void *src, size_t n);

char **ft_split(char const *s, char c);

#endif 