/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 15:28:15 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 15:36:55 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	apply_heredoc_redir(t_redir *redir)
{
	if (dup2(redir->heredoc_fd, STDIN_FILENO) == -1)
	{
		perror("minishell: dup2");
		return (FAILURE);
	}
	close(redir->heredoc_fd);
	return (SUCCESS);
}

static int	apply_fd_redir(t_redir *redir)
{
	int	target_fd;

	// TEST: >&- closes a file desctiptor.
	if (redir->file[1] == '-')
	{
		close(redir->fd_org);
		return (SUCCESS);
	}
	target_fd = ft_atoi(redir->file + 1);
	if (dup2(target_fd, redir->fd_org) == -1)
	{
		perror("minishell: dup2");
		return (FAILURE);
	}
	return (SUCCESS);
}

static int	apply_file_redir(t_redir *redir)
{
	int	fd;

	fd = -1;
	if (redir->type == REDIR_IN)
		fd = open(redir->file, O_RDONLY);
	else if (redir->type == REDIR_OUT)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (redir->type == APPEND)
		fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
		return (perror(redir->file), 0);
	if (dup2(fd, redir->fd_org) == -1)
	{
		close(fd);
		perror("minishell: dup2");
		return (0);
	}
	close(fd);
	return (SUCCESS);
}

// TODO: so many edge cases
int	apply_single_redir(t_redir *redir)
{
		if (redir->type == HEREDOC)
			return (apply_heredoc_redir(redir));
		// TEST: If a file is called '&sthg', it should be fine because the shell will go fd mode except if the filename is quoted !
		// FIX: A heredoc could also meet this condition
		if (redir->file[0] == '&')
			return (apply_fd_redir(redir));
		return (apply_file_redir(redir));
}

int	handle_redirections(t_redir *redirs)
{
	while (redirs)
	{
		if (redirs->type == HEREDOC)
		{
			if (apply_heredoc_redir(redirs) == FAILURE)
				return (FAILURE);
		}
		// TEST: If a file is called '&sthg', it should be fine because the shell will go fd mode except if the filename is quoted !
		else if (redirs->file[0] == '&')
		{
			if (apply_fd_redir(redirs) == FAILURE)
				return (FAILURE);
		}
		else
		{
			if (apply_file_redir(redirs) == FAILURE)
				return (FAILURE);
		}
		redirs = redirs->next;
	}
	return (SUCCESS);
}
