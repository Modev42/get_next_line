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
#include <stdlib.h>

size_t	ft_strlen(const char *s)
{
	size_t	len = 0;

	while (s && s[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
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

char	*ft_stradd(char *s1, char *s2)
{
	size_t	i = 0;
	size_t	j = 0;
	char	*res;

	if (!s1 && !s2)
		return (NULL);
	res = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!res)
		return (NULL);
	while (s1 && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	while (s2 && s2[j])
		res[i++] = s2[j++];
	res[i] = '\0';
	free(s1);
	return (res);
}

char	*ft_strcopy_until(char *src, char c)
{
	size_t	len = 0;
	char	*copy;

	if (!src)
		return (NULL);
	while (src[len] && src[len] != c)
		len++;
	if (src[len] == c)
		len++;
	copy = malloc(len + 1);
	if (!copy)
		return (NULL);
	for (size_t i = 0; i < len; i++)
		copy[i] = src[i];
	copy[len] = '\0';
	return (copy);
}

char	*ft_strcut(char *s, size_t start)
{
	size_t	len = ft_strlen(s);
	size_t	i = 0;
	char	*new_str;

	if (start >= len)
		return (free(s), NULL);
	new_str = malloc(len - start + 1);
	if (!new_str)
		return (NULL);
	while (s[start])
		new_str[i++] = s[start++];
	new_str[i] = '\0';
	free(s);
	return (new_str);
}

int	ft_has_line(char *s)
{
	if (!s)
		return (0);
	while (*s)
	{
		if (*s == '\n')
			return (1);
		s++;
	}
	return (0);
}
