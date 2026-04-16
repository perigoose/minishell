#include "minishell.h"

// Q: What happens if the token is a LEFT_PAREN ?
t_node	*parse_simple_cmd(t_token **token)
{
	t_node	*node;

	node = new_node(NODE_CMD);
	if (!node)
		return (NULL);
	while (*token && !is_control_operator_or_rparen_token((*token)->type))
	{
		if (is_redir_token((*token)->type))
		{
			if (!handle_redir_token(node->cmd, token))
				return (NULL);
		}
		else
		{
			if (!handle_word_or_quoted_or_left_paren_token(node->cmd, token))
				return (NULL);
		}
	}
	return (node);
}
