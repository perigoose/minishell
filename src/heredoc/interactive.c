/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   interactive.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evaristegalois <lrussier@student.42belgiu  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 13:53:25 by evaristegaloi     #+#    #+#             */
/*   Updated: 2026/04/29 13:53:25 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*read_heredoc_interactive(void)
{
	return (readline("> "));
}

static void	heredoc_child(t_redir *redir, int fd, int count_fd, t_sh *sh)
{
	int	count;

	count = heredoc_read_loop(redir, fd, sh, read_heredoc_interactive);
	write(count_fd, &count, sizeof(int));
	close(fd);
	exit(0);
}

static pid_t	fork_heredoc(t_redir *redir, int pipefd[2], int countfd[2], t_sh *sh)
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
		heredoc_child(redir, pipefd[1], countfd[1], sh);
	}
	sig_sigint_ignore();
	// NOTE: Prevents infinite waiting
	close(pipefd[1]);
	close(countfd[1]);
	return (pid);
}

// For signals:
// 1. Parent ignores SIGINT while child reads the heredoc
//    Otherwise, we would kill both processes and therefore kill the sh
// 2. When child is done, put parent signals back
static int	wait_heredoc(pid_t pid, int readfd, int countfd[2], t_sh *sh)
{
	int		status;
	int		lines_read;

	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	if (read(countfd[0], &lines_read, sizeof(int)) > 0)
		sh->line_number += lines_read + 1;
	close(countfd[0]);
	if (WIFSIGNALED(status))
	{
		close(readfd);
		return (0);
	}
	return (1);
}

// Forking the heredoc prevents the pipe full buffer issue
// Heredoc is saved in heredoc_fd for later
int	handle_heredoc_interactive(t_redir *redir, t_sh *sh)
{
	int		pipefd[2];
	int		countfd[2];
	pid_t	pid;

	if (pipe(pipefd) == -1 || pipe(countfd) == -1)
	{
		perror("pipe");
		return (0);
	}
	pid = fork_heredoc(redir, pipefd, countfd, sh);
	if (pid == -1)
	{
		close(pipefd[0]);
		close(pipefd[1]);
		close(countfd[0]);
		close(countfd[1]);
		return (0);
	}
	if (wait_heredoc(pid, pipefd[0], countfd, sh) == 0)
		return (0);
	redir->heredoc_fd = pipefd[0];
	return (1);
}
