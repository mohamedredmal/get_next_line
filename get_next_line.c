/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohfanid <mohfanid@tudent.1337.ma>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:43:22 by mohfanid          #+#    #+#             */
/*   Updated: 2026/12/18 15:02:38 by mohfanid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_from_file(int fd, char *stash)
{
	char	*buff;
	ssize_t	r;
	char	*temp;

	buff = malloc((size_t)BUFFER_SIZE + 1);
	if (!buff)
		return (free(stash), NULL);
	while (!ft_strchr(stash, '\n'))
	{
		r = read(fd, buff, BUFFER_SIZE);
		if (r == -1)
			return (free(buff), free(stash), NULL);
		if (r == 0)
			return (free(buff), stash);
		buff[r] = '\0';
		temp = ft_strjoin(stash, buff);
		if (!temp)
			return (free(buff), free(stash), NULL);
		free(stash);
		stash = temp;
	}
	free(buff);
	return (stash);
}

static char	*get_line(char *s)
{
	char	*line;
	size_t	slen;
	size_t	i;

	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (s[i] == '\n')
		i++;
	slen = i;
	line = malloc(slen + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < slen)
	{
		line[i] = s[i];
		i++;
	}
	line[slen] = '\0';
	return (line);
}

static int	get_rst(char **s)
{
	char	*rst;
	size_t	i;
	size_t	j;

	i = 0;
	while ((*s)[i] && (*s)[i] != '\n')
		i++;
	if ((*s)[i] == '\n')
		i++;
	if ((*s)[i] == '\0')
		return (free(*s), *s = NULL, 1);
	j = 0;
	while ((*s)[i + j])
		j++;
	rst = malloc(j + 1);
	if (!rst)
		return (0);
	j = 0;
	while ((*s)[i])
		rst[j++] = (*s)[i++];
	rst[j] = '\0';
	free(*s);
	*s = rst;
	return (1);
}

static int	extract_line(char **line, char **stash)
{
	*line = get_line(*stash);
	if (!*line)
		return (free(*stash), *stash = NULL, 0);
	if (!get_rst(stash))
		return (free(*line), free(*stash), *stash = NULL, 0);
	return (1);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0)
		return (NULL);
	if (BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_from_file(fd, stash);
	if (!stash)
		return (NULL);
	if (!extract_line(&line, &stash))
		return (NULL);
	return (line);
}
