/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipe.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 10:57:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 11:50:32 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	collect_cmds(t_node *node, t_list **cmd_list)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPE)
	{
		collect_cmds(node->left, cmd_list);
		collect_cmds(node->right, cmd_list);
	}
	if (node->type == NODE_CMD)
		ft_lstadd_back(cmd_list, ft_lstnew(node->cmd));
}

// OPTIONAL: Could the 2 ifs be merged into one ?
static void	execute_pipe_child(int prev_pipe_read, t_list *cmd_list, int *pipefd, t_shell *shell)
{
	int	ret;

	if (prev_pipe_read != -1)
	{
		if (dup2(prev_pipe_read, STDIN_FILENO) == -1)
			perror("dup2");
		close(prev_pipe_read);
	}
	if (cmd_list->next)
	{
		close(pipefd[0]);
		if (dup2(pipefd[1], STDOUT_FILENO) == -1)
			stub_error();
		close(pipefd[1]);
	}
	ret = exec_simple_command((t_cmd *)cmd_list->content, shell);
	// Exit is forced, for builtins
	exit(ret);
}

// TODO: Re-check the journey of the different fds in my head (with the fd table)
int	exec_pipeline(t_node *node, t_shell *shell)
{
	t_list	*cmd_list;
	int		prev_pipe_read;
	int		status;
	int		pipefd[2];
	pid_t	pid;

	cmd_list = NULL;
	prev_pipe_read = -1;
	status = 0;
	collect_cmds(node, &cmd_list);
	while (cmd_list)
	{
		if (cmd_list->next)
			if (pipe(pipefd) == -1)
				perror("pipe");
		pid = fork();
		if (pid == -1)
			perror("fork");
		if (pid == 0)
			execute_pipe_child(prev_pipe_read, cmd_list, pipefd, shell);
		if (prev_pipe_read != -1)
			close(prev_pipe_read);
		if (cmd_list->next)
		{
			close(pipefd[1]);
			prev_pipe_read = pipefd[0];
		}
		cmd_list = cmd_list->next;
	}
	waitpid(pid, &status, 0);
	while (wait(NULL) > 0)
		;
	return (WEXITSTATUS(status));
}
