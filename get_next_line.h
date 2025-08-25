/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meodev <meodev@student.42kocaeli.com.tr>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 16:25:41 by meodev            #+#    #+#             */
/*   Updated: 2025/08/22 16:25:42 by meodev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef G_NEXT_LINE_H
# define G_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stddef.h>

char	*get_next_line(int fd);
char	*ft_stradd(char *s1, char *s2);
char	*ft_strcut(char *s, size_t start);
char	*ft_strcopy_until(char *src, char c);
int		ft_has_line(char *s);
size_t	ft_strlen(const char *s);
char	*ft_strchr(const char *s, int c);

#endif
