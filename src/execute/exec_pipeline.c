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

static int	collect_cmds(t_node *node, t_list **cmds)
{
	t_list	*new;

	if (!node)
		return (1);
	if (node->type == NODE_PIPE)
	{
		collect_cmds(node->left, cmds);
		collect_cmds(node->right, cmds);
	}
	if (node->type == NODE_CMD)
	{
		new = ft_lstnew(node->cmd);
		if (!new)
			return (0);
		ft_lstadd_back(cmds, new);
	}
	return (1);
}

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

static int	fork_pipe_cmd(t_list *cmds, int *prev_read, int *fd, t_sh *sh)
{
	pid_t	pid;

	if (cmds->next && pipe(fd) == -1)
	{
		cleanup_pipe_fds(*prev_read, NULL, 0);
		return (err_perror("pipe", sh), -1);
	}
	pid = fork();
	if (pid == -1)
	{
		cleanup_pipe_fds(*prev_read, fd, cmds->next != NULL);
		return (err_perror("fork", sh), -1);
	}
	if (pid == 0)
		exec_pipe_child(*prev_read, cmds, fd, sh);
	if (*prev_read != -1)
		close(*prev_read);
	if (cmds->next)
	{
		close(fd[1]);
		*prev_read = fd[0];
	}
	return (pid);
}

int	exec_pipeline(t_node *node, t_sh *sh)
{
	t_list	*head;
	t_list	*cmds;
	int		prev_read;
	pid_t	last_pid;
	int		fd[2];
	int		status;

	head = NULL;
	prev_read = -1;
	last_pid = -1;
	if (!collect_cmds(node, &head))
	{
		ft_lstclear(&head, NULL);
		return (err_perror("collect_cmds", sh));
	}
	cmds = head;
	sig_sigint_ignore();
	while (cmds)
	{
		last_pid = fork_pipe_cmd(cmds, &prev_read, fd, sh);
		if (last_pid == -1)
			return (ft_lstclear(&head, NULL), 1);
		cmds = cmds->next;
	}
	ft_lstclear(&head, NULL);
	waitpid(last_pid, &status, 0);
	while (wait(NULL) > 0)
		continue ;
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
