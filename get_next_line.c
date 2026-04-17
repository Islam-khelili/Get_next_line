/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iskhelil <iskhelil@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 16:33:54 by iskhelil          #+#    #+#             */
/*   Updated: 2025/12/22 13:54:13 by iskhelil         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h> 

static char	*ft_append(char *text, char *buf, int n)
{
	char	*tmp;

	buf[n] = '\0';
	tmp = ft_strjoin(text, buf);
	free(text);
	return (tmp);
}

char	*update_static_char(char *text)
{
	char	*rest;
	int		i;

	i = 0;
	if (!text)
		return (NULL);
	while (text[i] && text[i] != '\n')
		i++;
	if (!text[i])
		return (free(text), NULL);
	rest = ft_substr(text, i + 1, ft_strlen(text) - i - 1);
	free(text);
	return (rest);
}

static char	*sub_line_from_text(char *text)
{
	char	*line;
	int		i;

	i = 0;
	if (!text || !text[0])
		return (NULL);
	while (text[i] && text[i] != '\n')
		i++;
	if (text[i] == '\n')
		i++;
	line = ft_substr(text, 0, i);
	return (line);
}

static char	*ft_read_fd(int fd, char *text)
{
	char	*buf;
	int		n;

	if (!text)
		text = ft_calloc(1, 1);
	if (!text)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(text), NULL);
	n = read(fd, buf, BUFFER_SIZE);
	while (n > 0)
	{
		text = ft_append(text, buf, n);
		if (!text)
			return (free(buf), NULL);
		if (ft_strchr(text, '\n'))
			break ;
		n = read(fd, buf, BUFFER_SIZE);
	}
	if (n < 0)
		return (free(text), free(buf), NULL);
	return (free(buf), text);
}

char	*get_next_line(int fd)
{
	static char		*text;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	text = ft_read_fd(fd, text);
	if (!text)
		return (NULL);
	line = sub_line_from_text(text);
	if (!line)
	{
		free(text);
		text = NULL;
		return (NULL);
	}
	text = update_static_char(text);
	return (line);
}
