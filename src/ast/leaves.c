#include "minishell.h"

static void	add_token_to_cmd(t_cmd *cmd, t_token **token)
{
	if (is_redir((*token)->type))
		add_redir_to_cmd(cmd, token);
	else
		add_word_to_cmd(cmd, token);
}

t_node	*parse_cmd(t_token **token)
{
	t_node	*node;

	node = new_node(NODE_CMD);
	while (*token && !is_ctrl_op_or_rparen((*token)->type))
		add_token_to_cmd(node->cmd, token);
	return (node);
}
