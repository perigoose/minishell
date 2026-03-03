/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 12:20:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/02 12:20:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	heredoc_child(t_redir *redir, int write_fd)
{
	char	*line;

	signal(SIGINT, SIG_DFL);
	while (1)
	{
		line = readline("> ");
		if (!line || !ft_strncmp(line, redir->file, ft_strlen(redir->file) + 1))
		{
			free(line);
			break;
		}
		ft_putendl_fd(line, write_fd);
		free(line);
	}
	close(write_fd);
	exit(0);
}

static int	handle_heredoc(t_redir *redir)
{
	int		pipefd[2];
	pid_t	pid;
	int		status;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (FAILURE);
	}
	pid = fork();
	if (pid == 0)
	{
		close(pipefd[0]);
		heredoc_child(redir, pipefd[1]);
	}
	// In order to prevent waiting indefinitely
	close(pipefd[1]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	signal(SIGINT, handle_sigint);
	if (WIFSIGNALED(status))
	{
		close(pipefd[0]);
		return(FAILURE);
	}
	// On sauvegarde ici pour lire le heredoc plus tard
	redir->heredoc_fd = pipefd [0];
	return (SUCCESS);
}

int	collect_heredocs(t_node *node)
{
	t_redir	*redir;

	if (!node)
		return (SUCCESS);
	if (node->type == NODE_CMD)
	{
		redir = node->cmd->redirs;
		while (redir)
		{
			if (redir->type == HEREDOC)
				if (handle_heredoc(redir) == FAILURE)
					return (FAILURE);
			redir = redir->next;
		}
		return(SUCCESS);
	}
	if (collect_heredocs(node->left) == FAILURE)
		return (FAILURE);
	return (collect_heredocs(node->right));
}
