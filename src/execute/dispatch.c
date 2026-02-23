/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 15:08:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
