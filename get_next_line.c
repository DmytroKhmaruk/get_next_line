/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkhmaruk <dkhmaruk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 18:03:59 by dkhmaruk          #+#    #+#             */
/*   Updated: 2026/06/08 15:14:30 by dkhmaruk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <unistd.h>

t_list	*f_l_node(t_list *lst)
{
	while (lst && lst->next)
		lst = lst->next;
	return (lst);
}

int	f_newline(t_list **lst)
{
	t_list	*last_node;
	int		i;

	last_node = f_l_node(*lst);
	if (!last_node)
		return (0);
	i = 0;
	while (last_node->content[i])
	{
		if (last_node->content[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

void	add_back(t_list **lst, char *buf)
{
	t_list	*new_node;
	t_list	*last_node;

	last_node = f_l_node(*lst);
	new_node = malloc(sizeof(t_list));
	if (!new_node)
	{
		free(buf);
		return ;
	}
	if (!last_node)
		*lst = new_node;
	else
		last_node->next = new_node;
	new_node->content = buf;
	new_node->next = NULL;
}

void	create_lst(t_list **lst, int fd)
{
	char	*buf;
	int		c_read;

	while (!f_newline(lst))
	{
		buf = malloc(BUFFER_SIZE +1);
		if (!buf)
			return ;
		c_read = read(fd, buf, BUFFER_SIZE);
		if (!c_read || c_read < 0)
		{
			free(buf);
			if (c_read < 0)
				del(lst, NULL, NULL);
			return ;
		}
		buf[c_read] = '\0';
		add_back(lst, buf);
	}
}

char	*get_next_line(int fd)
{
	static t_list	*lst = NULL;
	char			*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	create_lst(&lst, fd);
	if (!lst)
		return (NULL);
	next_line = g_line(lst);
	if (!next_line)
	{
		del(&lst, NULL, NULL);
		return (NULL);
	}
	if (!ft_clean(&lst))
	{
		free(next_line);
		return (NULL);
	}
	return (next_line);
}
/* 
#include <fcntl.h>
#include <stdio.h>
int	main(void)
{
	int		fd;
	char	*line;
	int		lines;

	lines = 1;
	fd = open("test.txt", O_RDONLY);
	line = get_next_line(fd);
	printf("[%d]-> %s\n", lines++, line);
	free(line);
	//while ((line = get_next_line(fd)))
	//{
	//	printf("[%d]-> %s\n", lines++, line);
	//	free(line);
	//}
	close(fd);
	return (0);
} */
#include <fcntl.h>
#include <stdio.h>
int	main(void)
{
	int		fd;
	char	*line;
	int		lines;

	lines = 1;
	fd = open("test1.txt", O_RDONLY);
	line = get_next_line(fd);
	printf("[%d]-> %s\n", lines++, line);
	free(line);
	line = get_next_line(fd);
	printf("[%d]-> %s\n", lines++, line);
	free(line);
	/* line = get_next_line(fd);
	printf("[%d]-> %s\n", lines++, line);
	free(line); */
	//while ((line = get_next_line(fd)))
	//{
	//	printf("[%d]-> %s\n", lines++, line);
	//	free(line);
	//}
	close(fd);
	return (0);
} 