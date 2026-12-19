/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haabdulr <haabdulr@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 11:50:11 by haabdulr          #+#    #+#             */
/*   Updated: 2026/12/19 12:10:17 by haabdulr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	found_newline(t_node *stash)
{
	int	i;

	if (!stash)
		return (0);
	while (stash)
	{
		i = 0;
		while (stash->content && stash->content[i])
		{
			if (stash->content[i] == '\n')
				return (1);
			i++;
		}
		stash = stash->next;
	}
	return (0);
}

t_node	*get_last_node(t_node *stash)
{
	if (!stash)
		return (NULL);
	while (stash->next)
		stash = stash->next;
	return (stash);
}

size_t	line_len_to_nl(t_node *stash)
{
	size_t	len;
	size_t	i;

	len = 0;
	while (stash)
	{
		i = 0;
		while (stash->content && stash->content[i])
		{
			len++;
			if (stash->content[i] == '\n')
				return (len);
			i++;
		}
		stash = stash->next;
	}
	return (len);
}

void	free_stash(t_node *stash, char *buf, int clear_buf)
{
	t_node	*tmp;

	while (stash)
	{
		tmp = stash->next;
		free(stash->content);
		free(stash);
		stash = tmp;
	}
	if (clear_buf && buf)
		free(buf);
}

int	append_node(t_node **stash, t_node **tail, char *buf, ssize_t n)
{
	t_node	*node;
	ssize_t	i;

	node = malloc(sizeof(t_node));
	if (!node)
		return (0);
	node->content = malloc((size_t)n + 1);
	if (!node->content)
		return (free(node), 0);
	i = -1;
	while (++i < n)
		node->content[i] = buf[i];
	node->content[n] = '\0';
	node->next = NULL;
	if (!*stash)
		*stash = node;
	else
		(*tail)->next = node;
	*tail = node;
	return (1);
}
