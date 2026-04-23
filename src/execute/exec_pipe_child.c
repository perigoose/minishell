/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe_child.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 22:30:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/22 22:37:45 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static void	dispatch_pipe_cmd(t_cmd *cmd, t_sh *sh)
{
	expand_argv(cmd, sh);
	if (!split_assigns(cmd))
		exit(1);
	if (!cmd->argv || !cmd->argv[0])
		exit(0);
	if (is_builtin(cmd->argv[0]))
	{
		if (!apply_assigns_to_env(&sh->env, cmd->assigns, 0))
		{
			err_perror("pipe", sh);
			exit(1);
		}
		exit(exec_builtin_parent(cmd, sh));
	}
	if (!apply_assigns_to_env(&sh->env, cmd->assigns, 1))
	{
		err_perror("pipe", sh);
		exit(1);
	}
	executor_child(cmd, sh);
}

void	exec_pipe_child(int prev_read, t_list *cmd, int *fd, t_sh *sh)
{
	sig_setup_child_signals();
	if (!setup_pipe_fds(prev_read, fd, cmd->next != NULL))
		exit(err_perror("dup2", sh));
	dispatch_pipe_cmd((t_cmd *)cmd->content, sh);
}
