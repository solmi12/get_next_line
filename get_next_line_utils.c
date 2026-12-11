/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/11 23:53:00 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

void	copy_line(t_list *list, char *line, int len)
{
	int	i;
	int j;

	i = 0;
	while (list && i < len)
	{
		j = 0;
		while (list->read_str[j] != '\0' && i < len)
			line[i++] = list->read_str[j++];
		list = list->next;
	}
}

int	line_len(t_list *list)
{
	int	len;
	int	i;

	len = 0;
	while(list)
	{
		i = 0;
		while (list->read_str[i] && list->read_str[i] != '\n')
			i++;
		len += i;
		if (list->read_str[i] == '\n')
			return (len + 1);
		list = list->next;
	}
	return (len);
}
