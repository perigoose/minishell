/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_and_or.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 10:59:45 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 11:00:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
