/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gunovell <gunovell@student.42lyon.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 09:35:24 by gunovell          #+#    #+#             */
/*   Updated: 2026/12/29 11:06:03 by gunovell         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	pos_char(char *str, char searched)
{
	int	i;

	i = 0;
	while (str[i] != searched)
	{
		if (str[i] == '\0')
			return (-1);
		i++;
	}
	return (i);
}

char	*liberate_stash(char *stash, int len)
{
	char	*new_stash;
	int		new_len;

	new_len = ft_strlen(stash + len);
	if (new_len == 0)
	{
		free(stash);
		return (NULL);
	}
	new_stash = malloc(sizeof(char) * new_len + 1);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	ft_memcpy(new_stash, stash + len, new_len + 1);
	free(stash);
	return (new_stash);
}

char	*process_line(char **stash)
{
	char	*line;
	int		len;
	int		pos;

	pos = pos_char(*stash, '\n');
	if (pos == -1)
		len = ft_strlen(*stash);
	else
		len = pos + 1;
	line = malloc(len + 1);
	if (!line)
		return (make_it_free(stash, NULL));
	ft_memcpy(line, *stash, len);
	line[len] = '\0';
	*stash = liberate_stash(*stash, len);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	ssize_t		bytes_reads;

	bytes_reads = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buffer)
		return (make_it_free(&stash, &buffer));
	while (bytes_reads > 0 && (!stash || !ft_strchr(stash, '\n')))
	{
		bytes_reads = read(fd, buffer, BUFFER_SIZE);
		if (bytes_reads < 0)
			return (make_it_free(&stash, &buffer));
		buffer[bytes_reads] = '\0';
		stash = ft_strjoin(stash, buffer);
		if (!stash)
			return (make_it_free(&stash, &buffer));
	}
	if (!stash || !*stash)
		return (make_it_free(&stash, &buffer));
	free(buffer);
	return (process_line(&stash));
}
