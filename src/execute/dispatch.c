/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/11 11:07:53 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// NOTE: Returns exit_status (0, 1, 127)
// NOTE: Builtins execute directly in the parent (no fork)
int	execute_node(t_node *node, t_shell *shell)
{
	int	status;

	// TODO: Is this fine and necessary?
	if (!node)
		status = 1;
	if (node->type == NODE_AND)
		status = exec_and(node, shell);
	else if (node->type == NODE_OR)
		status = exec_or(node, shell);
	else if (node->type == NODE_PIPE)
		status = exec_pipeline(node, shell);
	else if (node->type == NODE_CMD)
		status = exec_command(node, shell);
	shell->exit_status = status;
	return (status);
}
