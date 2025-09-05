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

static char	*set_new_remainder(char *remainder)
{
	char	*nl_ptr;
	char	*new_remainder;
	char	*p;

	nl_ptr = gnl_strchr(remainder, '\n');
	if (!nl_ptr)
	{
		free(remainder);
		return (NULL);
	}
	new_remainder = malloc(gnl_strlen(nl_ptr + 1) + 1);
	if (!new_remainder)
		return (NULL);
	p = new_remainder;
	nl_ptr++;
	while (*nl_ptr)
		*p++ = *nl_ptr++;
	*p = '\0';
	free(remainder);
	return (new_remainder);
}

static char	*build_line_from_remainder(const char *remainder)
{
	const char	*nl_ptr;
	char		*line;
	char		*p;
	size_t		len;

	if (!*remainder)
		return (NULL);
	nl_ptr = gnl_strchr(remainder, '\n');
	if (nl_ptr)
		len = (nl_ptr - remainder) + 1;
	else
		len = gnl_strlen(remainder);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	p = line;
	while (*remainder && len--)
		*p++ = *remainder++;
	*p = '\0';
	return (line);
}

static char	*read_from_descriptor(int fd, char *remainder)
{
	char	*buffer;
	ssize_t	bytes_read;

	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
	{
		free(remainder);
		return (NULL);
	}
	bytes_read = 1;
	while (bytes_read > 0 && !gnl_strchr(remainder, '\n'))
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
		{
			free(buffer);
			free(remainder);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		remainder = append_buffer(remainder, buffer);
	}
	free(buffer);
	return (remainder);
}

char	*get_next_line(int fd)
{
	static char	*remainder[4096];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	remainder[fd] = read_from_descriptor(fd, remainder[fd]);
	if (!remainder[fd])
		return (NULL);
	line = build_line_from_remainder(remainder[fd]);
	remainder[fd] = set_new_remainder(remainder[fd]);
	return (line);
}