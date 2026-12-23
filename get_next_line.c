/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/23 14:22:51 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	create(t_list **list, int fd)
{
	char	*buf;
	int		nbr_char;

	if (*list && found_new_line((*list)->read_str))
		return ;
	while (1)
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return ;
		nbr_char = read(fd, buf, BUFFER_SIZE);
		if (nbr_char <= 0)
		{
			free(buf);
			if (nbr_char < 0)
				free_list(list);
			return ;
		}
		buf[nbr_char] = '\0';
		append(list, buf);
		if (found_new_line(buf))
			return ;
	}
}

static char	*get_rest(char *str)
{
	char	*rest;
	int		i;
	int		j;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	if (!str[i])
		return (NULL);
	rest = malloc(BUFFER_SIZE + 1);
	if (!rest)
		return (NULL);
	j = 0;
	while (str[i])
		rest[j++] = str[i++];
	rest[j] = '\0';
	return (rest);
}

char	*get(t_list *list)
{
	char	*line;
	int		len;

	len = 0;
	len = line_len(list);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	line[len] = '\0';
	copy_line (list, line, len);
	return (line);
}

void	free_list(t_list **list)
{
	t_list	*last;
	t_list	*next;
	char	*rest;

	last = *list;
	while (last->next)
		last = last->next;
	rest = get_rest(last->read_str);
	while (*list)
	{
		next = (*list)->next;
		free((*list)->read_str);
		free(*list);
		*list = next;
	}
	if (rest)
		append(list, rest);
}

char	*get_next_line(int fd)
{
	static t_list	*list;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	create(&list, fd);
	if (list == NULL)
		return (NULL);
	line = get(list);
	free_list(&list);
	return (line);
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("test.txt", O_RDONLY);
//	line = get_next_line(fd);
//	printf("[%s]", line);
// 	//while ((line = get_next_line(fd)) != NULL)
// 	//{
// 	//	printf("%s", line);
// 	//	free(line);
// 	//}
// 	close(fd);
// 	return (0);
// }
