/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meodev <meodev@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 16:37:50 by meodev            #+#    #+#             */
/*   Updated: 2025/08/22 16:37:52 by meodev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <stdlib.h>
#include <unistd.h>

static int	read_from_fd(int fd, char **fd_stash)
{
	char	*temp;
	ssize_t	readed;

	temp = malloc(BUFFER_SIZE + 1);
	if (!temp)
		return (-1);
	readed = 1;
	while (!ft_has_line(fd_stash[fd]) && readed > 0)
	{
		readed = read(fd, temp, BUFFER_SIZE);
		if (readed < 0)
		{
			free(temp);
			free(fd_stash[fd]);
			fd_stash[fd] = NULL;
			return (-1);
		}
		temp[readed] = '\0';
		fd_stash[fd] = ft_stradd(fd_stash[fd], temp);
	}
	free(temp);
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*fd_stash[1024];
	char		*line;
	size_t		i;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_from_fd(fd, fd_stash) == -1 || !fd_stash[fd])
		return (NULL);
	line = ft_strcopy_until(fd_stash[fd], '\n');
	i = 0;
	while (fd_stash[fd][i] && fd_stash[fd][i] != '\n')
		i++;
	if (fd_stash[fd][i] == '\n')
		i++;
	fd_stash[fd] = ft_strcut(fd_stash[fd], i);
	return (line);
}

