/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_and_or.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 10:59:45 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 11:48:48 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_and(t_node *node, t_sh *sh)
{
	int	status;

	status = exec_node(node->left, sh);
	if (!status)
		status = exec_node(node->right, sh);
	return (status);
}

int	exec_or(t_node *node, t_sh *sh)
{
	int	status;

	status = exec_node(node->left, sh);
	if (status)
		status = exec_node(node->right, sh);
	return (status);
}
