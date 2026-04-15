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

// TODO: mettre dans token utils a la place de ast utils ? 
// TODO: centraliser avec fonction suivante
int	is_control_operator_token(int type)
{
	return (type == PIPE
		|| type == AND
		|| type == OR);
}

// TODO: Maybe rename theses utils as the name kind of conflicts with lexer function names
int	is_control_operator_or_rparen_token(int type)
{
	return (type == PIPE
		|| type == AND
		|| type == OR
		|| type == RIGHT_PAREN);
}

int	is_redir_token(int type)
{
	return (type == REDIR_IN
		|| type == REDIR_OUT
		|| type == HEREDOC
		|| type == APPEND);
}

int	is_word_or_quoted_token(int type)
{
	return (type == WORD
		|| type == SINGLE_QUOTED
		|| type == DOUBLE_QUOTED);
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
		node->cmd = malloc(sizeof(t_cmd));
		if (!node->cmd)
		{
			free(node);
			return (NULL);
		}
		node->cmd->argv = NULL;
		node->cmd->redirs = NULL;
	}
	return (node);
}
