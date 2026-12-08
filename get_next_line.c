/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2013/11/18 13:37:42 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/08 15:17:20 by msoulmi          ###   ########.fr       */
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