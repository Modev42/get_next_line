/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meodev <meodev@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 16:25:31 by meodev            #+#    #+#             */
/*   Updated: 2025/08/22 16:25:33 by meodev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	gnl_strlen(const char *s)
{
	const char	*start;

	start = s;
	while (*s)
		s++;
	return (s - start);
}

char	*gnl_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

char	*append_buffer(char *remainder_orig, const char *buffer)
{
	char	*new_str;
	char	*p;
	char	*remainder_ptr;

	if (!remainder_orig)
	{
		remainder_orig = (char *)malloc(1);
		remainder_orig[0] = '\0';
	}
	new_str = malloc(gnl_strlen(remainder_orig) + gnl_strlen(buffer) + 1);
	if (!new_str)
		return (NULL);
	p = new_str;
	remainder_ptr = remainder_orig;
	while (*remainder_ptr)
		*p++ = *remainder_ptr++;
	while (*buffer)
		*p++ = *buffer++;
	*p = '\0';
	free(remainder_orig);
	return (new_str);
}