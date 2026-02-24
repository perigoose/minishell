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

// NOTE: Returns exit_status (0, 1, 127)
// NOTE: Builtins execute directly in the parent (no fork)
int	exec_node(t_node *node, t_shell *shell)
{
	pid_t	pid;
	int		status;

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
	{
		if (is_builtin(node->cmd->argv[0]))
			return (exec_simple_command(node->cmd, shell));
		else
		{
			pid = fork();
			if (pid == -1)
				stub_error();
			if (pid == 0)
				// Child: execute the command
				// failure -> it will exit()
				// success -> execve replaces everything
				exec_simple_command(node->cmd, shell);
			waitpid(pid, &status, 0);
			return (WEXITSTATUS(status));
		}
	}
	return (1);
}
