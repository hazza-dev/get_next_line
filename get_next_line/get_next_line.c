/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haabdulr <haabdulr@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 11:49:52 by haabdulr          #+#    #+#             */
/*   Updated: 2026/12/19 12:09:43 by haabdulr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	read_to_stash(int fd, t_node **stash, t_node **tail)
{
	char	*buf;
	ssize_t	n;

	buf = malloc((size_t)BUFFER_SIZE);
	if (!buf)
		return (0);
	while (!*tail || !found_newline(*tail))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			return (free_stash(*stash, buf, 1), *stash = NULL, *tail = NULL, 0);
		if (n == 0)
			break ;
		if (!append_node(stash, tail, buf, n))
			return (free_stash(*stash, buf, 1), *stash = NULL, *tail = NULL, 0);
	}
	free(buf);
	return (1);
}

static char	*extract_line(t_node *stash)
{
	char	*line;
	size_t	len;
	size_t	i;
	size_t	j;

	len = line_len_to_nl(stash);
	if (len == 0)
		return (NULL);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (stash && j < len)
	{
		i = 0;
		while (stash->content[i] && j < len)
			line[j++] = stash->content[i++];
		stash = stash->next;
	}
	line[j] = '\0';
	return (line);
}

static t_node	*make_rem_node(const char *src)
{
	t_node	*node;
	size_t	len;
	size_t	i;

	len = 0;
	while (src[len])
		len++;
	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->content = malloc(len + 1);
	if (!node->content)
		return (free(node), NULL);
	i = -1;
	while (++i < len)
		node->content[i] = src[i];
	node->content[len] = '\0';
	node->next = NULL;
	return (node);
}

static t_node	*trim_stash(t_node *stash, t_node **tail)
{
	t_node	*clean;
	t_node	*last;
	size_t	i;

	last = *tail;
	if (!last)
		return (*tail = NULL, NULL);
	i = 0;
	while (last->content[i] && last->content[i] != '\n')
		i++;
	if (!last->content[i] || !last->content[i + 1])
		return (free_stash(stash, NULL, 0), *tail = NULL, NULL);
	clean = make_rem_node(last->content + i + 1);
	free_stash(stash, NULL, 0);
	*tail = clean;
	return (clean);
}

char	*get_next_line(int fd)
{
	static t_node	*stash;
	static t_node	*tail;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!read_to_stash(fd, &stash, &tail))
		return (NULL);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	stash = trim_stash(stash, &tail);
	if (!line)
		return (free_stash(stash, NULL, 0), stash = NULL, tail = NULL, NULL);
	return (line);
}
