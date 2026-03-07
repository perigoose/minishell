/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   branches.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 14:43:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 18:03:14 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Prevent segfault with `()`
// TODO: Multiple parentheses (2 or more) are arithmetic evaluations and are not supposed to work in minishell as well
t_node	*parse_parentheses(t_token **token)
{
	t_node	*node;

	if (*token && (*token)->type == LEFT_PAREN)
	{
		*token = (*token)->next;
		node = parse_and_or(token);
		if (!node)
			return (NULL);
		if (!*token || (*token)->type != RIGHT_PAREN)
			return (NULL);
		*token = (*token)->next;
		return (node);
	}
	return (parse_simple_cmd(token));
}

// TODO: Throw parsing error in case of unfinished commands (e.g. `ls |`) ?
t_node	*parse_pipeline(t_token **token)
{
	t_node	*left;
	t_node	*node;

	left = parse_parentheses(token);
	if (!left)
		return (NULL);
	while (*token && (*token)->type == PIPE)
	{
		node = new_node(NODE_PIPE);
		if (!node)
			return (NULL);
		// Old tree becomes left child
		node->left = left;
		*token = (*token)->next;
		// Parses the new command
		node->right = parse_parentheses(token);
		if (!node->right)
			// TODO: free left
			return (NULL);
		// IMPORTANT: Left becomes the current node for the next round
		left = node;
	}
	return (left);
}

t_node	*parse_and_or(t_token **token)
{
	t_node	*left;
	t_node	*node;

	left = parse_pipeline(token);
	if (!left)
		return (NULL);
	while (*token && ((*token)->type == AND || (*token)->type == OR))
	{
		if ((*token)->type == AND)
			node = new_node(NODE_AND);
		else
			node = new_node(NODE_OR);
		if (!node)
			return (NULL);
		node->left = left;
		*token = (*token)->next;
		node->right = parse_pipeline(token);
		if (!node->right)
			return (NULL);
		// IMPORTANT: Left becomes the current node for the next round
		left = node;
	}
	// Return left, as it is the root for the next round
	return (left);
}
