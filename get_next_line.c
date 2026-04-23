/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anasimi <anasimi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 09:08:58 by anasimi           #+#    #+#             */
/*   Updated: 2026/01/20 10:22:57 by anasimi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_and_stash(int fd, char *stash)
{
	char	*buf;
	char	*tmp;
	int		r;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (NULL);
	r = 1;
	while (r > 0 && !ft_strchr(stash, '\n'))
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r < 0)
			return (free(buf), free(stash), NULL);
		buf[r] = '\0';
		tmp = stash;
		stash = ft_strjoin(stash, buf);
		free(tmp);
	}
	free(buf);
	return (stash);
}

static char	*extract_line(char **stash)
{
	char	*line;
	char	*nl;
	char	*tmp;

	if (!*stash || **stash == '\0')
		return (free(*stash), *stash = NULL, NULL);
	nl = ft_strchr(*stash, '\n');
	if (nl)
	{
		line = ft_substr(*stash, 0, nl - *stash + 1);
		tmp = ft_strdup(nl + 1);
		free(*stash);
		*stash = tmp;
		return (line);
	}
	line = ft_strdup(*stash);
	free(*stash);
	*stash = NULL;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_and_stash(fd, stash);
	if (!stash)
		return (NULL);
	return (extract_line(&stash));
}

// #include <stdio.h>
// #include <fcntl.h>

// int main(void)
// {
//     int fd = open("test.txt", O_RDONLY);
//     char *line;

//     while ((line = get_next_line(fd)))
//     {
//         printf("%s", line);
//         free(line);
//     }
//     close(fd);
//     return (0);
// }

// int main(int argc, char **argv){

//     int fd = open(argv[1], O_RDONLY);
//     printf("1 ->>   %s \n", get_next_line(fd) );
//     printf("2 ->>   %s \n", get_next_line(fd) );
//     printf("3 ->>   %s \n", get_next_line(fd) );
//     return (0);
// }