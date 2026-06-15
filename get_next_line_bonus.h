/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkhmaruk <dkhmaruk@student.42vienna.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 15:39:03 by dkhmaruk          #+#    #+#             */
/*   Updated: 2026/05/18 17:58:10 by dkhmaruk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <stdlib.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}	t_list;

t_list	*f_l_node(t_list *lst);
int		len_b_n(t_list *lst);
void	copy_str(t_list *lst, char *str, int size);
char	*g_line(t_list *lst);
void	del(t_list **lst, t_list *clean_node, char *buf);
int		ft_clean(t_list **lst);
char	*get_next_line(int fd);

#endif
