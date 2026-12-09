/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/09 16:43:18 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	created(t_list **list, int fd)
{
	char	*buf;
	int		nbr_char;

	if (*list && found_new_line((*list)->read_str))
		return;
	while (1)
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return;
		nbr_char = read(fd, buf, BUFFER_SIZE);
		if (nbr_char <= 0)
		{
			free(buf);
			return;
		}
		buf[nbr_char] = '\0';
		append(list, buf);
		if (found_new_line(buf))
			return;
	}
}

char	*get_line(t_list *list)
{
	char	*line;
	t_list	*node;
	int		len;
	int		i;

	len = 0;
	node = list;
	while (node)
	{
		i = 0;
		while (node->read_str[i] != '\n' && node->read_str[i] != '\0')
			i++;
		if (node->read_str[i] == '\n')
		{
			len = len + i + 1;
			break;
		}
		len += strlen(node->read_str);
		node = node->next;
	}
	line = malloc(len + 1);
	line[len] = '\0';
	strjoin(list, line);
	return (line);
}

void	free_list(t_list **list)
{
	
}

char	*get_next_line(int fd)
{
	static t_list	*list;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	created(&list, fd);
	if (list == NULL)
		return (NULL);
	line = get_line(list);
	free_list(&list);
	return (line);
}

#include <fcntl.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s\n", line);
		free(line);
	}
	close(fd);
	return (0);
}
