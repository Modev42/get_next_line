/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meodev <meodev@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 16:25:14 by meodev            #+#    #+#             */
/*   Updated: 2025/08/22 16:25:15 by meodev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

static int	read_into_buffer(int fd, char **stash)
{
	char	*chunk;
	ssize_t	bytes;

	chunk = malloc(BUFFER_SIZE + 1);
	if (!chunk)
		return (-1);
	bytes = 1;
	while (!ft_has_line(*stash) && bytes > 0)
	{
		bytes = read(fd, chunk, BUFFER_SIZE);
		if (bytes < 0)
		{
			free(chunk);
			free(*stash);
			*stash = NULL;
			return (-1);
		}
		chunk[bytes] = '\0';
		*stash = ft_stradd(*stash, chunk);
	}
	free(chunk);
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	size_t		i;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_into_buffer(fd, &stash) == -1 || !stash || !*stash)
		return (NULL);
	line = ft_strcopy_until(stash, '\n');
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	stash = ft_strcut(stash, i);
	return (line);
}

