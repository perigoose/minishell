/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 11:48:11 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	exec_single_cmd_node(t_node *node, t_shell *shell)
{
	pid_t	pid;
	int		status;

	expand_argv(node->cmd->argv, shell);
	// If command is empty after expansion, bash should do nothing and send back 0 (are we sure?)
	if (!node->cmd->argv || !node->cmd->argv[0])
		return (0);
	if (is_builtin(node->cmd->argv[0]))
		return (exec_builtin_parent(node->cmd, shell));
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
		// Child executes the command (failure -> will exit, success -> execve replaces everything)
		exec_simple_command(node->cmd, shell);
	waitpid(pid, &status, 0);
	return (handle_child_status(status));
}

// NOTE: Returns exit_status (0, 1, 127)
// NOTE: Builtins execute directly in the parent (no fork)
int	exec_node(t_node *node, t_shell *shell)
{
	// TODO: Is this fine and necessary?
	if (!node)
		return (1);
	if (node->type == NODE_AND)
		return (exec_and(node, shell));
	else if (node->type == NODE_OR)
		return (exec_or(node, shell));
	else if (node->type == NODE_PIPE)
		return (exec_pipeline(node, shell));
	else if (node->type == NODE_CMD)
		return (exec_single_cmd_node(node, shell));
	return (1);
}
