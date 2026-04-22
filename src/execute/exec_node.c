/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_node.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/18 15:45:15 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// !node should not happen, but this is defensive programming
int	exec_node(t_node *node, t_shell *shell)
{
	int	status;

	if (!node)
		return (1);
	if (node->type == NODE_AND)
		status = exec_and(node, shell);
	else if (node->type == NODE_OR)
		status = exec_or(node, shell);
	else if (node->type == NODE_PIPE)
		status = exec_pipeline(node, shell);
	else
		status = exec_cmd(node->cmd, shell);
	shell->exit_status = status;
	return (status);
}
