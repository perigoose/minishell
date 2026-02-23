/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_dispatch.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 10:35:58 by lrussier         ###   ########.fr       */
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

static void	execute_child(int prev_pipe_read, t_list *cmd_list, int *pipefd, t_shell *shell)
{
	// Could the 2 ifs be merged into one ?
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
	exec_simple_command((t_cmd *)cmd_list->content, shell);
}

// refaire le chemin des differents fd dans ma tete (avec le tableau)
static int	exec_pipeline(t_node *node, t_shell *shell)
{
	t_list	*cmd_list;
	int		prev_pipe_read;
	int		pipefd[2];
	pid_t	pid;
	int		status;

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
			execute_child(prev_pipe_read, cmd_list, pipefd, shell);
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
	while (wait(NULL))
		;
	return (WEXITSTATUS(status));
}

int	exec_and(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = exec_node(node->left, shell);
	if (!exit_status)
		exit_status = exec_node(node->right, shell);
	return (exit_status);
}

int	exec_or(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = exec_node(node->left, shell);
	// or >= 1
	if (exit_status)
		exit_status = exec_node(node->right, shell);
	return (exit_status);
}

// Returns exit_status (0, 1, 127)
int	exec_node(t_node *node, t_shell *shell)
{
	pid_t	pid;
	int		status;

	if (!node)
		// is it fine ?
		return (1);
	if (node->type == NODE_AND)
		return (exec_and(node, shell));
	else if (node->type == NODE_OR)
		return (exec_or(node, shell));
	else if (node->type == NODE_PIPE)
		return (exec_pipeline(node, shell));
	else if (node->type == NODE_CMD)
	{
		// A. Is it a SAFE buitlin that can run in the parent ?? (e.g. cd, exit)
		// NOTE: I have not seen this concept before (seems like builtins and SAFE builtins are the same)
		if (is_builtin(node->cmd->argv[0]))
			// execute directly in the parent (no fork)
			return (exec_simple_command(node->cmd, shell));
		// B. External command
		else
		{
			pid = fork();
			if (pid == -1)
				stub_error();
			if (pid == 0)
				// child: execute the command
				// failure -> it will exit()
				// success -> execve replaces everything
				exec_simple_command(node->cmd, shell);

			waitpid(pid, &status, 0);
			return (WEXITSTATUS(status));
		}
	}
	return (1);
}
