#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <unistd.h>
# include <stdlib.h>

char	*get_next_line(int fd);
size_t	slen(const char *str);
char	*clear_line(char *line);
char	*ft_strjoin(char const *s1, char const *s2);

#endif
