/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/09 15:59:25 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}


int	found_new_line(char	*str)
{
	int	i;
	
	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

void	append(t_list **list, char *buf)
{
	t_list	*new_node;
	t_list	*last_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
	{
		free(buf);
		return ;
	}
	new_node->read_str = buf;
	new_node->next = NULL;
	if (*list == NULL)
	{
		*list = new_node;
		return;
	}
	last_node = *list; 
	while(last_node->next)
		last_node = last_node->next;
	last_node->next = new_node;
}

void	ft_bzero(char *s, int n)
{
	size_t			i;
	unsigned char	*p;

	p = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		p[i] = 0;
		i++;
	}
}


void	strjoin(t_list *list, char *line)
{
	int	i;
	int j;

	i = 0;
	while (list)
	{
		j = 0;
		while (line[i] != '\0' && list->read_str[j] != '\0')
		{
			line[i] = list->read_str[j];
			j++;
			i++;
		}
		list = list->next;
	}
}
