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

static t_node	*parse_parentheses(t_token **token)
{
	t_node	*inner;

	if (!*token || (*token)->type != LEFT_PAREN)
		return (parse_simple_cmd(token));
	*token = (*token)->next;
	inner = parser(token);
	if (!inner)
		return (NULL);
	*token = (*token)->next;
	return (inner);
}

// node->left = left -> Old ast becomes left child
static t_node	*attach_pipe(t_token **token, t_node *left)
{
	t_node	*node;

	node = new_node(NODE_PIPE);
	if (!node)
		return (free_ast(left), NULL);
	node->left = left;
	*token = (*token)->next;
	node->right = parse_parentheses(token);
	if (!node->right)
		return (free_ast(node), NULL);
	return (node);
}

// Return left (= root for next round)
static t_node	*parse_pipeline(t_token **token)
{
	t_node	*left;

	left = parse_parentheses(token);
	while (left && *token && (*token)->type == PIPE)
		left = attach_pipe(token, left);
	return (left);
}

static t_node	*attach_and_or(t_token **token, t_node *left)
{
	t_node	*node;

	if ((*token)->type == AND)
		node = new_node(NODE_AND);
	else
		node = new_node(NODE_OR);
	if (!node)
		return (free_ast(left), NULL);
	node->left = left;
	*token = (*token)->next;
	node->right = parse_pipeline(token);
	if (!node->right)
		return (free_ast(node), NULL);
	return (node);
}

// Return left (= root for next round)
t_node	*parser(t_token **token)
{
	t_node	*left;

	left = parse_pipeline(token);
	while (left && *token && ((*token)->type == AND || (*token)->type == OR))
		left = attach_and_or(token, left);
	return (left);
}
