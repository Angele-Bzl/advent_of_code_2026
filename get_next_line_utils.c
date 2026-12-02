#include "get_next_line.h"

size_t	slen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*clear_line(char *line)
{
	if (line)
		free(line);
	return (NULL);
}
