/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: balmaras <balmaras@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 16:21:19 by balmaras          #+#    #+#             */
/*   Updated: 2025/10/31 13:27:27 by balmaras         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*free_and_null(char *s)
{
	if (s)
		free(s);
	return (NULL);
}

char	*read_s(int fd, char *stash)
{
	char	*buf;
	int		read_b;

	if (!stash)
		stash = ft_strdup_gnl("");
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free_and_null(stash));
	read_b = 1;
	while (!ft_strchr_gnl(stash, '\n') && read_b > 0)
	{
		read_b = read(fd, buf, BUFFER_SIZE);
		if (read_b < 0)
		{
			free (buf);
			free (stash);
			return (NULL);
		}
		buf[read_b] = '\0';
		stash = ft_strjoin_gnl(stash, buf);
		if (!stash)
			return (free_and_null (buf));
	}
	free(buf);
	return (stash);
}

char	*line_to_read(char *stash_ptr)
{
	char	*line;
	size_t	len;
	char	*nl_ptr;

	if (!stash_ptr)
		return (NULL);
	nl_ptr = ft_strchr_gnl(stash_ptr, '\n');
	if (nl_ptr)
		len = nl_ptr - stash_ptr + 1;
	else
		len = ft_strlen_gnl(stash_ptr);
	line = ft_substr_gnl(stash_ptr, 0, len);
	if (!line || *line == '\0')
		return (free_and_null(line));
	return (line);
}

char	*cut_line(char *stash)
{
	char	*nl_pt;
	char	*n_sta;
	size_t	len;

	if (!stash)
		return (NULL);
	nl_pt = ft_strchr_gnl(stash, '\n');
	if (!nl_pt || (*(nl_pt + 1) == '\0'))
		return (free_and_null(stash));
	len = ft_strlen_gnl(nl_pt + 1);
	n_sta = ft_substr_gnl(nl_pt + 1, 0, len);
	free(stash);
	return (n_sta);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_s(fd, stash);
	if (!stash)
		return (NULL);
	if (*stash == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = line_to_read(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = cut_line(stash);
	return (line);
}

//#include <fcntl.h>
//#include <stdio.h>

//int	main()
//{
//	int		fd;
//	char	*line;

//	fd = open("test.txt", O_RDONLY);
//	if (fd == -1)
//	{
//		perror("Error opening file");
//		return (1);
//	}
//	line = get_next_line(fd);
//	printf("%s", line);
//	free(line);
//	line = get_next_line(fd);
//	printf("%s", line);
//	free(line);
//	close(fd);
//	return (0);
//}
