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
		perror("mish: dup2");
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
		perror("mish: dup2");
		return (FAILURE);
	}
	return (SUCCESS);
}

static int	apply_file_redir(t_redir *redir, t_shell *shell)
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
	{
		ft_putstr_fd("mish: ", 2);
		if (!shell->is_interactive)
			ft_dprintf(2, "line %d: ", shell->line_number);
		perror(redir->file);
		return (0);
	}
	if (dup2(fd, redir->fd_org) == -1)
	{
		close(fd);
		perror("mish: dup2");
		return (0);
	}
	close(fd);
	return (SUCCESS);
}


static int	err_redir_ambiguous(t_redir *redir, char **matches, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "%s: ambiguous redirect\n", redir->file);
	free_array(matches);
	return (FAILURE);
}

static int	expand_single_redir_wildcard(t_redir *redir, t_shell *shell)
{
	char	**matches;
	int		len;

	matches = get_wildcard_matches(redir->file);
	len = ft_arrlen(matches);
	if (len > 1)
		return(err_redir_ambiguous(redir, matches, shell));
	if (len == 1)
	{
		free(redir->file);
		redir->file = ft_strdup(matches[0]);
	}
	free_array(matches);
	return (SUCCESS);
}

// TODO: Many edge cases
int	handle_redirections(t_redir *redirs, t_shell *shell)
{
	char	*expanded;
	int		ret;

	while (redirs)
	{
		if (redirs->type == HEREDOC)
			return (apply_heredoc_redir(redirs));
		expanded = expand_raw(redirs->file, shell);
		if (!expanded)
			return (FAILURE);
		free(redirs->file);
		redirs->file = expanded;
		if (expand_single_redir_wildcard(redirs, shell) == FAILURE)
			return (FAILURE);
		// TEST: If a file is called '&sthg', it should be fine because the shell will go with fd mode except if the filename is quoted !
		// FIX: A heredoc could also meet this condition
		if (redirs->file[0] == '&')
			ret = apply_fd_redir(redirs);
		else
			ret = apply_file_redir(redirs, shell);
		if (ret != SUCCESS)
			return (FAILURE);
		redirs = redirs->next;
	}
	return (SUCCESS);
}
