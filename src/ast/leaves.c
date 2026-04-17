/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   leaves.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 16:49:29 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 18:03:17 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	add_token_to_cmd(t_cmd *cmd, t_token **token)
{
	if (is_redir((*token)->type))
		return (add_redir_to_cmd(cmd, token));
	return (add_word_to_cmd(cmd, token));
}

t_node	*parse_simple_cmd(t_token **token)
{
	t_node	*node;

	node = new_node(NODE_CMD);
	if (!node)
		return (NULL);
	while (*token && !is_ctrl_op_or_rparen((*token)->type))
		if (!add_token_to_cmd(node->cmd, token))
			return (free_ast(node), NULL);
	return (node);
}
