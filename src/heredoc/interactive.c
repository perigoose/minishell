/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   interactive.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:09:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:09:51 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*read_hdc_line_interactive(void)
{
	return (readline("> "));
}

static void	hdc_child(t_redir *redir, int wfd, int cnt_wfd, t_sh *sh)
{
	int	start_line;
	int	cnt_lines;
	int	status;

	start_line = sh->line_nb;
	status = read_hdc(redir, wfd, sh, read_hdc_line_interactive);
	cnt_lines = sh->line_nb - start_line;
	write(cnt_wfd, &cnt_lines, sizeof(int));
	close(cnt_wfd);
	close(wfd);
	if (!status)
		err_perror("heredoc", sh);
	child_exit(NULL, NULL, sh, !status);
}

// SIG_IGN before fork to avoid ^C race window with sigint_shell handler.
static pid_t	fork_hdc(t_redir *redir, int wfd, int cnt_wfd, t_sh *sh)
{
	pid_t	pid;

	sig_sigint_ignore();
	pid = fork();
	if (pid == -1)
		return (sig_setup_parent_signals(), err_perror("fork", sh), -1);
	if (pid == 0)
	{
		sig_sigint_default();
		hdc_child(redir, wfd, cnt_wfd, sh);
	}
	return (pid);
}

static int	wait_hdc(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	if (WIFSIGNALED(status))
		return (g_signal = WTERMSIG(status), 0);
	if (WIFEXITED(status) && WEXITSTATUS(status))
		return (0);
	return (1);
}

int	prepare_hdc_interactive(t_redir *redir, t_sh *sh)
{
	int		wfd;
	int		rfd;
	int		cnt_fd[2];
	pid_t	pid;
	int		cnt_lines;

	if (!create_hdc_tempfile(&wfd, &rfd))
		return (err_perror("heredoc", sh), 0);
	if (pipe(cnt_fd) == -1)
		return (close(wfd), close(rfd), err_perror("pipe", sh), 0);
	pid = fork_hdc(redir, wfd, cnt_fd[1], sh);
	close(wfd);
	close(cnt_fd[1]);
	if (pid == -1)
		return (close(rfd), close(cnt_fd[0]), 0);
	if (!wait_hdc(pid))
		return (close(rfd), close(cnt_fd[0]), 0);
	if (read(cnt_fd[0], &cnt_lines, sizeof(int)) > 0)
		sh->line_nb += cnt_lines;
	close(cnt_fd[0]);
	redir->hdc_fd = rfd;
	return (1);
}
