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

static char	*read_hdc_interactive(void)
{
	return (readline("> "));
}

// Child: writes body to tempfile via fd (write_fd), exits.
// Exit 0 = OK, exit 1 = malloc fail (parent reads via WEXITSTATUS).
static void	hdc_child(t_redir *redir, int fd, t_sh *sh)
{
	int	ok;

	ok = read_hdc(redir, fd, sh, read_hdc_interactive);
	close(fd);
	if (!ok)
		err_perror("heredoc", sh);
	child_exit(NULL, NULL, sh, !ok);
}

// Fork to isolate SIGINT: ^C kills the heredoc reader without
// touching the main shell. SIG_IGN installed BEFORE fork to close
// the race window where ^C could hit the parent's sigint_shell
// handler before the child installs SIG_DFL.
static pid_t	fork_hdc(t_redir *redir, int fd, t_sh *sh)
{
	pid_t	pid;

	sig_sigint_ignore();
	pid = fork();
	if (pid == -1)
		return (sig_setup_parent_signals(), err_perror("fork", sh), -1);
	if (pid == 0)
	{
		sig_sigint_default();
		hdc_child(redir, fd, sh);
	}
	return (pid);
}

// Sets g_signal on child SIGINT so update_exit_status_with_signal()
// turns exit_status into 130 next REPL turn.
// Returns 1 on clean exit, 0 on signal or child malloc fail.
static int	wait_hdc(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	if (WIFSIGNALED(status))
		return (g_signal = WTERMSIG(status), 0);
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
		return (0);
	return (1);
}

// Fork to isolate SIGINT: ^C kills the heredoc reader without
// touching the main shell. Installed BEFORE fork to close the race
// window where ^C hits the parent's sigint_shell handler before the
// child has time to install SIG_DFL.
// redir->hdc_fd will later be duped2 onto stdin
int	handle_hdc_interactive(t_redir *redir, t_sh *sh)
{
	int		write_fd;
	int		read_fd;
	pid_t	pid;

	if (!create_hdc_tempfile(&write_fd, &read_fd))
		return (err_perror("heredoc", sh), 0);
	pid = fork_hdc(redir, write_fd, sh);
	if (pid == -1)
		return (close(write_fd), close(read_fd), 0);
	close(write_fd);
	if (!wait_hdc(pid))
		return (close(read_fd), 0);
	redir->hdc_fd = read_fd;
	return (1);
}
