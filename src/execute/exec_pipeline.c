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

static void	execute_pipe_child(int prev_pipe_read, t_list *cmd_list, int *pipefd, t_shell *shell)
{
	t_cmd	*cmd_to_execute;

	set_up_child_signals();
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
			perror("dup2");
		close(pipefd[1]);
	}
	cmd_to_execute = (t_cmd *)cmd_list->content;
	expand_argv(cmd_to_execute, shell);
	// la aussi, comme pour les commandes simples, des checks sont surement redondants
	if (!cmd_to_execute->argv || !cmd_to_execute->argv[0] || !*cmd_to_execute->argv[0])
		exit(0);
	if (handle_redirections(cmd_to_execute->redirs, shell) == FAILURE)
		exit(1);
	if (is_builtin(cmd_to_execute->argv[0]))
		exit(run_builtin_func(cmd_to_execute, shell));
	handle_unexported_variable(cmd_to_execute->argv, shell);
	exec_simple_command(cmd_to_execute, shell);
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
		continue ;
	return (handle_child_status(status));
}
