/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkhmaruk <dkhmaruk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 17:55:01 by dkhmaruk          #+#    #+#             */
/*   Updated: 2026/06/08 15:11:53 by dkhmaruk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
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
	static t_list	*lst[1024];
	char			*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1024)
		return (NULL);
	create_lst(&lst[fd], fd);
	if (!lst[fd])
		return (NULL);
	next_line = g_line(lst[fd]);
	if (!next_line)
	{
		del(&lst[fd], NULL, NULL);
		return (NULL);
	}
	if (!ft_clean(&lst[fd]))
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
	int		fd2;
	char	*line;
	int		l1;
	int		l2;

	fd = open("test_bonus.txt", O_RDONLY);
	fd2 = open("test_bonus2.txt", O_RDONLY);
	l1 = 1;
	l2 = 1;
	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);
	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);
	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);

//	line = get_next_line(3000);
//	printf("%s\n", line);
	close(fd);
	close(fd2);
	return (0);
} */

#include <fcntl.h>
#include <stdio.h>
int	main(void)
{
	int		fd;
	int		fd2;
	char	*line;
	int		l1;
	int		l2;

	fd = open("test1.txt", O_RDONLY);
	fd2 = open("test2.txt", O_RDONLY);
	l1 = 1;
	l2 = 1;
	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);
	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);
 	line = get_next_line(fd);
	printf("text1 [%d]-> %s\n", l1++, line);
	free(line);
	line = get_next_line(fd2);
	printf("text2 [%d]-> %s\n", l2++, line);
	free(line);

//	line = get_next_line(3000);
//	printf("%s\n", line);
	close(fd);
	close(fd2);
	return (0);
}
