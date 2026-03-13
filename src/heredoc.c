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

static void	heredoc_child(t_redir *redir, int write_fd, int count_fd, t_shell *shell)
{
	char	*line;
	char	*line_expanded;
	int		line_count;

	line_count = 0;
	signal(SIGINT, SIG_DFL);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			ft_putstr_fd("mish: warning: here-document at line ", 2);
			ft_putstr_fd(ft_itoa(shell->line_number), 2);
			ft_putstr_fd(" delimited by end-of-file (wanted `", 2);
			ft_putstr_fd(redir->file, 2);
			ft_putendl_fd("')", 2);
			break ;
		}
		if (!ft_strncmp(line, redir->file, ft_strlen(redir->file) + 1))
		{
			free(line);
			break ;
		}
		if (redir->is_eof_quoted == 0)
		{
			line_expanded = expand_raw(line, shell);
			free(line);
			line = line_expanded;
		}
		ft_putendl_fd(line, write_fd);
		free(line);
		line_count++;
	}
	write(count_fd, &line_count, sizeof(int));
	close(write_fd);
	exit(0);
}

static int	handle_heredoc(t_redir *redir, t_shell *shell)
{
	int		pipefd[2];
	int		countfd[2];
	pid_t	pid;
	int		status;
	int		lines_read;

	if (pipe(pipefd) == -1 || pipe(countfd) == -1)
	{
		perror("pipe");
		return (FAILURE);
	}
	// NOTE: apparently, this fork prevents the pipe full buffer issue?
	pid = fork();
	if (pid == 0)
	{
		close(pipefd[0]);
		close(countfd[0]);
		heredoc_child(redir, pipefd[1], countfd[1], shell);
	}
	// Prevent infinite waiting
	close(pipefd[1]);
	close(countfd[1]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	signal(SIGINT, handle_sigint);
	if (read(countfd[0], &lines_read, sizeof(int)) > 0)
		shell->line_number += lines_read + 1;
	close(countfd[0]);
	if (WIFSIGNALED(status))
	{
		close(pipefd[0]);
		return (FAILURE);
	}
	// On sauvegarde ici pour lire le heredoc plus tard
	redir->heredoc_fd = pipefd[0];
	return (SUCCESS);
}

int	collect_heredocs(t_node *node, t_shell *shell)
{
	t_redir	*redir;

	if (!node)
		return (SUCCESS);
	if (node->type == NODE_CMD)
	{
		redir = node->cmd->redirs;
		while (redir)
		{
			if (redir->type == HEREDOC && handle_heredoc(redir, shell) == FAILURE)
					return (FAILURE);
			redir = redir->next;
		}
		return (SUCCESS);
	}
	if (collect_heredocs(node->left, shell) == FAILURE)
		return (FAILURE);
	return (collect_heredocs(node->right, shell));
}
