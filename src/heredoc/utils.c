/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evaristegalois <lrussier@student.42belgiu  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 14:01:53 by evaristegaloi     #+#    #+#             */
/*   Updated: 2026/04/29 14:01:53 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Shared: expand + write a single heredoc line
static void	write_heredoc_line(char *line, t_redir *redir, int fd, t_sh *sh)
{
	char	*expanded;

	if (redir->is_eof_quoted == 0)
	{
		expanded = expander(line, sh);
		free(line);
		line = expanded;
	}
	ft_putendl_fd(line, fd);
	free(line);
}

// Shared: read loop (only the read function differs)
// read_fn returns a malloc'd line without newline, or NULL on EOF
int	heredoc_read_loop(t_redir *redir, int fd, t_sh *sh, char *(*read_fn)(void))
{
	char	*line;
	int		count;

	count = 0;
	while (1)
	{
		line = read_fn();
		if (!line)
		{
			err_heredoc_eof(sh, redir);
			break ;
		}
		if (!ft_strcmp(line, redir->file))
		{
			free(line);
			break ;
		}
		write_heredoc_line(line, redir, fd, sh);
		count++;
	}
	return (count);
}
