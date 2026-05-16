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

static void	hdc_child(t_hdc_ctx *ctx, t_sh *sh)
{
	int	start_line;
	int	cnt_lines;
	int	status;

	close(ctx->rfd);
	close(ctx->cnt_fd[0]);
	close(sh->saved_stdin);
	start_line = sh->line_nb;
	status = read_hdc(ctx->redir, ctx->wfd, sh, read_hdc_line_interactive);
	cnt_lines = sh->line_nb - start_line;
	write(ctx->cnt_fd[1], &cnt_lines, sizeof(int));
	close(ctx->cnt_fd[1]);
	close(ctx->wfd);
	if (!status && g_signal)
		child_exit(NULL, NULL, sh, 130);
	if (!status)
		err_perror("heredoc", sh);
	child_exit(NULL, NULL, sh, !status);
}

// SIG_IGN before fork to avoid ^C race window with sigint_shell handler.
static pid_t	fork_hdc(t_hdc_ctx *ctx, t_sh *sh)
{
	pid_t	pid;

	sig_sigint_ignore();
	pid = fork();
	if (pid == -1)
		return (sig_setup_parent_signals(), err_perror("fork", sh), -1);
	if (pid == 0)
	{
		sig_setup_hdc_signals();
		hdc_child(ctx, sh);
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
	if (WIFEXITED(status) && WEXITSTATUS(status) == 130)
		return (g_signal = SIGINT, 0);
	if (WIFEXITED(status) && WEXITSTATUS(status))
		return (0);
	return (1);
}

int	prepare_hdc_interactive(t_redir *redir, t_sh *sh)
{
	t_hdc_ctx	ctx;
	pid_t		pid;
	int			cnt_lines_read;

	ctx.redir = redir;
	if (!create_hdc_tempfile(&ctx.wfd, &ctx.rfd))
		return (err_perror("heredoc", sh), 0);
	if (pipe(ctx.cnt_fd) == -1)
		return (close(ctx.wfd), close(ctx.rfd), err_perror("pipe", sh), 0);
	pid = fork_hdc(&ctx, sh);
	close(ctx.wfd);
	close(ctx.cnt_fd[1]);
	if (pid == -1)
		return (close(ctx.rfd), close(ctx.cnt_fd[0]), 0);
	if (!wait_hdc(pid))
		return (close(ctx.rfd), close(ctx.cnt_fd[0]), 0);
	if (read(ctx.cnt_fd[0], &cnt_lines_read, sizeof(int)) > 0)
		sh->line_nb += cnt_lines_read;
	close(ctx.cnt_fd[0]);
	redir->hdc_fd = ctx.rfd;
	return (1);
}
