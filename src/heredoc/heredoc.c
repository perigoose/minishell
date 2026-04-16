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

// TODO: Remplacer countfd sans variable globale?
// 			- exit(line_count) in the child
// 			- we catch it in the parent with WEXITSTATUS(status)
// 			Limit: exit() encodes on 8 bits → max 255 lines (but it's fine for a minishell)
// TODO: Rename write_fd to heredoc_fd ?

static void	err_heredoc_eof(t_shell *shell, t_redir *redir)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "warning: here-document at line %d ", shell->line_number);
	ft_dprintf(2, "delimited by end-of-file (wanted `%s')\n", redir->file);
}

// Shared: expand + write a single heredoc line
static void	write_heredoc_line(char *line, t_redir *redir, int write_fd, t_shell *shell)
{
	char	*expanded;

	if (redir->is_eof_quoted == 0)
	{
		expanded = expand_raw(line, shell);
		free(line);
		line = expanded;
	}
	ft_putendl_fd(line, write_fd);
	free(line);
}

// Shared: read loop (only the read function differs)
// read_fn returns a malloc'd line without newline, or NULL on EOF
static int	heredoc_read_loop(t_redir *redir, int write_fd, t_shell *shell, char *(*read_fn)(void))
{
	char	*line;
	int		count;

	count = 0;
	while (1)
	{
		line = read_fn();
		if (!line)
		{
			err_heredoc_eof(shell, redir);
			break ;
		}
		// la le + 1 y est
		if (!ft_strncmp(line, redir->file, ft_strlen(redir->file) + 1))
		{
			free(line);
			break ;
		}
		write_heredoc_line(line, redir, write_fd, shell);
		count++;
	}
	return (count);
}

/* ******************* */
/*     INTERACTIVE     */
/* ******************* */
static char *read_heredoc_interactive(void)
{
	return (readline("> "));
}

static void	heredoc_child(t_redir *redir, int write_fd, int count_fd, t_shell *shell)
{
	int	count;

	count = heredoc_read_loop(redir, write_fd, shell, read_heredoc_interactive);
	write(count_fd, &count, sizeof(int));
	close(write_fd);
	exit(0);
}

static pid_t	fork_heredoc(t_redir *redir, int pipefd[2], int countfd[2], t_shell *shell)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (-1);
	}
	if (pid == 0)
	{
		sig_sigint_default();
		// TODO: avant ou apres la fonction heredoc_child ?
		close(pipefd[0]);
		close(countfd[0]);
		heredoc_child(redir, pipefd[1], countfd[1], shell);
	}
	sig_sigint_ignore();
	// NOTE: Prevents infinite waiting
	close(pipefd[1]);
	close(countfd[1]);
	return (pid);
}

// For signals:
// 1. Parent ignores SIGINT while child reads the heredoc
//    Otherwise, we would kill both processes and therefore kill the shell
// 2. When child is done, put parent signals back
static int	wait_heredoc(pid_t pid, int readfd, int countfd[2], t_shell *shell)
{
	int		status;
	int		lines_read;

	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	if (read(countfd[0], &lines_read, sizeof(int)) > 0)
		shell->line_number += lines_read + 1;
	close(countfd[0]);
	if (WIFSIGNALED(status))
	{
		close(readfd);
		return (FAILURE);
	}
	return (SUCCESS);
}

// Forking the heredoc prevents the pipe full buffer issue
// Heredoc is saved in heredoc_fd for later
static int	handle_heredoc_interactive(t_redir *redir, t_shell *shell)
{
	int		pipefd[2];
	int		countfd[2];
	pid_t	pid;

	if (pipe(pipefd) == -1 || pipe(countfd) == -1)
	{
		perror("pipe");
		return (FAILURE);
	}
	pid = fork_heredoc(redir, pipefd, countfd, shell);
	if (pid == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		close(countfd[0]);
		close(countfd[1]);
		return (FAILURE);
	}
	if (wait_heredoc(pid, pipefd[0], countfd, shell) == FAILURE)
		return (FAILURE);
	redir->heredoc_fd = pipefd[0];
	return (SUCCESS);
}

/* *********************** */
/*     NON-INTERACTIVE     */
/* *********************** */

static int	handle_heredoc_non_interactive(t_redir *redir, t_shell *shell)
{
	int		pipefd[2];
	int		count;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (FAILURE);
	}
	count = heredoc_read_loop(redir, pipefd[1], shell, read_line_non_interactive);
	close(pipefd[1]);
	shell->line_number += count;
	redir->heredoc_fd = pipefd[0];
	return(SUCCESS);
}

/* **************** */
/*     DISPATCH     */
/* **************** */

static int	handle_heredoc(t_redir *redir, t_shell *shell)
{
	if (shell->is_interactive)
		return (handle_heredoc_interactive(redir, shell));
	return (handle_heredoc_non_interactive(redir, shell));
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
