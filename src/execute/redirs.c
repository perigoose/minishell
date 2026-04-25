/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 15:28:15 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:34:49 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// pipe fd[1] (write) : refcount = 1
//   -> process A finishes
//   -> close(fd[1])
//   -> refcount = 0
//   -> kernel marks pipe "no more writer"
//   -> next read(fd[0]) returns 0
//
// refcount > 0 => read() blocks (waiting for data)
// This is why not closing the good end of the pipe in the child or parent
// will block the process indefinitely

// Open with the right flags based on redir type
static int	open_redir_file(t_redir *redir)
{
	if (redir->type == REDIR_IN)
		return (open(redir->file, O_RDONLY));
	else if (redir->type == REDIR_OUT)
		return (open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644));
	else if (redir->type == APPEND)
		return (open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644));
	return (-1);
}

// Open file + dup2 onto target fd
static int	apply_file_redir(t_redir *redir, t_sh *sh)
{
	int	fd;

	fd = open_redir_file(redir);
	if (fd == -1)
		return (err_redir_perror(redir, sh), 0);
	if (dup2(fd, redir->fd_org) == -1)
		return (close(fd), err_redir_dup2(sh), 0);
	close(fd);
	return (1);
}

// Reuse existing heredoc fd as stdin
// `redir->heredoc_fd = -1` to avoid free_redirs trying to re-close a closed fd
// Double close is a UB (-1 (EBADF) or potential exploit?)
// Reinitializing is a good practice
static int	apply_heredoc_redir(t_redir *redir, t_sh *sh)
{
	if (dup2(redir->heredoc_fd, STDIN_FILENO) == -1)
	{
		close(redir->heredoc_fd);
		redir->heredoc_fd = -1;
		return (err_redir_dup2(sh), 0);
	}
	close(redir->heredoc_fd);
	redir->heredoc_fd = -1;
	return (1);
}

static int	apply_one_redir(t_redir *redir, t_sh *sh)
{
	if (redir->type == HEREDOC)
		return (apply_heredoc_redir(redir, sh));
	if (!expand_redir_file(redir, sh))
		return (0);
	return (apply_file_redir(redir, sh));
}

int	handle_redirections(t_redir *redirs, t_sh *sh)
{
	while (redirs)
	{
		if (!apply_one_redir(redirs, sh))
			return (0);
		redirs = redirs->next;
	}
	return (1);
}
