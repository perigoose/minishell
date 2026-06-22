#include "minishell.h"

static t_node	*parse_parentheses(t_token **token)
{
	t_node	*inner;

	if (!*token || (*token)->type != LEFT_PAREN)
		return (parse_cmd(token));
	*token = (*token)->next;
	inner = parser(token);
	*token = (*token)->next;
	return (inner);
}

static t_node	*attach_pipe(t_token **token, t_node *left)
{
	t_node	*node;

	node = new_node(NODE_PIPE);
	node->left = left;
	*token = (*token)->next;
	node->right = parse_parentheses(token);
	return (node);
}

static t_node	*parse_pipeline(t_token **token)
{
	t_node	*left;

	left = parse_parentheses(token);
	while (*token && (*token)->type == PIPE)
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
	node->left = left;
	*token = (*token)->next;
	node->right = parse_pipeline(token);
	return (node);
}

t_node	*parser(t_token **token)
{
	t_node	*left;

	left = parse_pipeline(token);
	while (*token && ((*token)->type == AND || (*token)->type == OR))
		left = attach_and_or(token, left);
	return (left);
}
