/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 10:57:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/02 12:56:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Cleanup of parent fds if pipe() or fork() fails
// -> read-fd is closed
// -> SIGPIPE
// -> will kill upstream children if they try to write again
//    or we might have to wait for their natural death if they don't write...
//    NB: issue if there is a `cat` upstream, for example
// -> wait() will reap all the children
static void	cleanup_pipe_fds(int prev_read, int *fd, int has_pipe)
{
	if (prev_read != -1)
		close(prev_read);
	if (has_pipe)
	{
		close(fd[0]);
		close(fd[1]);
	}
}

static int	fork_pipe_cmd(t_pipe_ctx *ctx, t_sh *sh)
{
	pid_t	pid;

	if (ctx->cmd->next && pipe(ctx->fd) == -1)
	{
		cleanup_pipe_fds(ctx->prev_read, NULL, 0);
		return (err_perror("pipe", sh), -1);
	}
	pid = fork();
	if (pid == -1)
	{
		cleanup_pipe_fds(ctx->prev_read, ctx->fd, ctx->cmd->next != NULL);
		return (err_perror("fork", sh), -1);
	}
	if (pid == 0)
		exec_pipe_child(ctx, sh);
	if (ctx->prev_read != -1)
		close(ctx->prev_read);
	if (ctx->cmd->next)
	{
		close(ctx->fd[1]);
		ctx->prev_read = ctx->fd[0];
	}
	return (pid);
}

static pid_t	fork_all_cmds(t_list *cmds, t_sh *sh)
{
	t_pipe_ctx	ctx;
	pid_t		last_pid;

	ctx.head = cmds;
	ctx.prev_read = -1;
	ctx.cmd = cmds;
	last_pid = -1;
	while (ctx.cmd)
	{
		last_pid = fork_pipe_cmd(&ctx, sh);
		if (last_pid == -1)
			return (last_pid);
		ctx.cmd = ctx.cmd->next;
	}
	return (last_pid);
}

static int	wait_pipeline(pid_t last_pid)
{
	int	status;
	int	tmp;
	int	sigint_received;

	status = 0;
	sigint_received = 0;
	if (last_pid != -1)
		waitpid(last_pid, &status, 0);
	while (wait(&tmp) > 0)
		if (WIFSIGNALED(tmp) && WTERMSIG(tmp) == SIGINT)
			sigint_received = 1;
	if (sigint_received && !WIFSIGNALED(status))
		ft_putstr_fd("\n", 2);
	sig_setup_parent_signals();
	return (handle_child_status(status));
}

int	exec_pipeline(t_node *node, t_sh *sh)
{
	t_list	*cmds;
	pid_t	last_pid;

	cmds = NULL;
	if (!flatten_pipeline_to_list(node, &cmds))
		return (ft_lstclear(&cmds, NULL), err_perror("collect_cmds", sh));
	sig_sigint_ignore();
	last_pid = fork_all_cmds(cmds, sh);
	ft_lstclear(&cmds, NULL);
	return (wait_pipeline(last_pid));
}
