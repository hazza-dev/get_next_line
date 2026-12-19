/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haabdulr <haabdulr@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 11:49:24 by haabdulr          #+#    #+#             */
/*   Updated: 2026/12/19 12:11:51 by haabdulr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <sys/types.h>
# include <unistd.h>

typedef struct s_node
{
	char			*content;
	struct s_node	*next;
}	t_node;

char	*get_next_line(int fd);
int		found_newline(t_node *stash);
t_node	*get_last_node(t_node *stash);
size_t	line_len_to_nl(t_node *stash);
void	free_stash(t_node *stash, char *buf, int clear_buf);
int		append_node(t_node **stash, t_node **tail, char *buf, ssize_t n);

#endif
