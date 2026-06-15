/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkhmaruk <dkhmaruk@student.42vienna.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 17:56:05 by dkhmaruk          #+#    #+#             */
/*   Updated: 2026/05/18 19:28:38 by dkhmaruk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	len_b_n(t_list *lst)
{
	int	i;
	int	len;

	if (!lst)
		return (0);
	len = 0;
	while (lst)
	{
		i = 0;
		while (lst->content[i])
		{
			if (lst->content[i] == '\n')
				return (++len);
			i++;
			len++;
		}
		lst = lst->next;
	}
	return (len);
}

void	copy_str(t_list *lst, char *str, int size)
{
	int	i;
	int	j;

	if (!lst)
		return ;
	j = 0;
	while (lst)
	{
		i = 0;
		while (lst->content[i] && j < size)
			str[j++] = lst->content[i++];
		lst = lst->next;
	}
	str[j] = '\0';
}

char	*g_line(t_list *lst)
{
	int		s_len;
	char	*next_str;

	if (!lst)
		return (NULL);
	s_len = len_b_n(lst);
	next_str = malloc(sizeof(char) * (s_len + 1));
	if (!next_str)
		return (NULL);
	copy_str(lst, next_str, s_len);
	return (next_str);
}

void	del(t_list **lst, t_list *clean_node, char *buf)
{
	t_list	*tmp;

	while (*lst)
	{
		tmp = (*lst)->next;
		free((*lst)->content);
		free(*lst);
		*lst = tmp;
	}
	if (!clean_node)
		return ;
	if (clean_node && clean_node->content[0])
		*lst = clean_node;
	else
	{
		free(buf);
		free(clean_node);
	}
}

int	ft_clean(t_list **lst)
{
	t_list	*last_node;
	t_list	*clean_node;
	int		i;
	int		j;
	char	*buf;

	last_node = f_l_node(*lst);
	i = 0;
	while (last_node->content[i] && last_node->content[i] != '\n')
		i++;
	if (last_node->content[i] == '\n')
		i++;
	if (!last_node->content[i])
		return (del (lst, NULL, NULL), 1);
	buf = malloc(BUFFER_SIZE + 1);
	clean_node = malloc(sizeof(t_list));
	if (!buf || !clean_node)
		return (free(buf), free(clean_node), del(lst, NULL, NULL), 0);
	j = 0;
	while (last_node->content[i])
		buf[j++] = last_node->content[i++];
	buf[j] = '\0';
	clean_node->content = buf;
	clean_node->next = NULL;
	return (del(lst, clean_node, buf), 1);
}
