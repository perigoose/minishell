/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_child.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 22:30:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:19:39 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	close_other_heredocs(t_list *cmds, t_list *current)
{
	t_redir	*redir;

	while (cmds)
	{
		if (cmds != current)
		{
			redir = ((t_cmd *)cmds->content)->redirs;
			while (redir)
			{
				if (redir->type == HEREDOC && redir->hdc_fd >= 0)
				{
					close(redir->hdc_fd);
					redir->hdc_fd = 1;
				}
				redir = redir->next;
			}
		}
		cmds = cmds ->next;
	}
}

static int	setup_pipe_fds(int prev_read, int *fd, int has_next)
{
	if (prev_read != -1)
	{
		if (dup2(prev_read, STDIN_FILENO) == -1)
			return (0);
		close(prev_read);
	}
	if (has_next)
	{
		close(fd[0]);
		if (dup2(fd[1], STDOUT_FILENO) == -1)
			return (0);
		close(fd[1]);
	}
	return (1);
}

static void	free_inherited_state(t_list *cmds)
{
	ft_lstclear(&cmds, NULL);
	get_next_line(-1);
}

static void	dispatch_pipe_cmd(t_cmd *cmd, t_sh *sh)
{
	int	status;

	if (!expand_argv(cmd, sh))
		child_exit(NULL, NULL, sh, 1);
	if (!split_assigns(cmd))
		child_exit(NULL, NULL, sh, 1);
	if (!cmd->argv || !cmd->argv[0])
		child_exit(NULL, NULL, sh, 0);
	if (is_builtin(cmd->argv[0]))
	{
		if (!apply_assigns_to_env(&sh->env, cmd->assigns, 0))
			child_exit(NULL, NULL, sh, err_perror("pipe", sh));
		sig_sigpipe_ignore();
		status = exec_builtin_parent(cmd, sh);
		child_exit(NULL, NULL, sh, status);
	}
	if (!apply_assigns_to_env(&sh->env, cmd->assigns, 1))
		child_exit(NULL, NULL, sh, err_perror("pipe", sh));
	executor_child(cmd, sh);
}

void	exec_pipe_child(t_pipe_ctx *ctx, t_sh *sh)
{
	t_cmd	*target;

	close_inherited_fds(sh);
	close_other_heredocs(ctx->head, ctx->cmd);
	sig_setup_child_signals();
	if (!setup_pipe_fds(ctx->prev_read, ctx->fd, ctx->cmd->next != NULL))
		exit(err_perror("dup2", sh));
	target = (t_cmd *)ctx->cmd->content;
	free_inherited_state(ctx->head);
	dispatch_pipe_cmd(target, sh);
}
