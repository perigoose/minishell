/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:26:52 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 18:03:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->assigns = NULL;
	cmd->redirs = NULL;
	cmd->seg_array = NULL;
	return (cmd);
}

t_node	*new_node(t_node_type type)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->type = type;
	node->left = NULL;
	node->right = NULL;
	node->cmd = NULL;
	if (type == NODE_CMD)
	{
		node->cmd = new_cmd();
		if (!node->cmd)
			return (free(node), NULL);
	}
	return (node);
}

int	flatten_pipeline_to_list(t_node *node, t_list **cmds)
{
	t_list	*new;

	if (!node)
		return (1);
	if (node->type == NODE_PIPE)
	{
		flatten_pipeline_to_list(node->left, cmds);
		flatten_pipeline_to_list(node->right, cmds);
	}
	if (node->type == NODE_CMD)
	{
		new = ft_lstnew(node->cmd);
		if (!new)
			return (0);
		ft_lstadd_back(cmds, new);
	}
	return (1);
}

