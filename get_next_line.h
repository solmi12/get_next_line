/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msoulmi <msoulmi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/15 15:37:05 by msoulmi           #+#    #+#             */
/*   Updated: 2026/12/12 16:48:15 by msoulmi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <stdlib.h>
# include <unistd.h>
# include <stdint.h>
# include <stdio.h>
# include <fcntl.h>

typedef struct s_list
{
	char			*read_str;
	struct s_list	*next;
}		t_list;

char	*get_next_line(int fd);
void	free_list(t_list **list);
char	*get_line(t_list *list);
void	create(t_list **list, int fd);
int		line_len(t_list *list);
void	copy_line(t_list *list, char *line, int len);
void	append(t_list **list, char *buf);
int		found_new_line(char	*str);
#endif
