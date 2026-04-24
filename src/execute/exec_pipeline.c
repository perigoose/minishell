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

static int	fork_pipe_cmd(t_list *cmd, int *prev_read, int *fd, t_sh *sh)
{
	pid_t	pid;

	if (cmd->next && pipe(fd) == -1)
	{
		cleanup_pipe_fds(*prev_read, NULL, 0);
		return (err_perror("pipe", sh), -1);
	}
	pid = fork();
	if (pid == -1)
	{
		cleanup_pipe_fds(*prev_read, fd, cmd->next != NULL);
		return (err_perror("fork", sh), -1);
	}
	if (pid == 0)
		exec_pipe_child(*prev_read, cmd, fd, sh);
	if (*prev_read != -1)
		close(*prev_read);
	if (cmd->next)
	{
		close(fd[1]);
		*prev_read = fd[0];
	}
	return (pid);
}

static pid_t	fork_all_cmds(t_list *cmds, t_sh *sh)
{
	pid_t	last_pid;
	int		prev_read;
	int		fd[2];

	last_pid = -1;
	prev_read = -1;
	while (cmds)
	{
		last_pid = fork_pipe_cmd(cmds, &prev_read, fd, sh);
		if (last_pid == -1)
			return (last_pid);
		cmds = cmds->next;
	}
	return (last_pid);
}

static int	wait_pipeline(pid_t last_pid)
{
	int	status;

	status = 0;
	if (last_pid != -1)
		waitpid(last_pid, &status, 0);
	while (wait(NULL) > 0)
		continue ;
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
