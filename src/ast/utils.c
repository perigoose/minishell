#include "minishell.h"

t_node	*new_node(t_node_type type)
{
	t_node	*node;

	node = xcalloc(1, sizeof(t_node));
	node->type = type;
	if (type == NODE_CMD)
		node->cmd = xcalloc(1, sizeof(t_cmd));
	return (node);
}

void	flatten_pipeline_to_list(t_node *node, t_list **cmds)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPE)
	{
		flatten_pipeline_to_list(node->left, cmds);
		flatten_pipeline_to_list(node->right, cmds);
	}
	if (node->type == NODE_CMD)
		ft_lstadd_back(cmds, xlstnew(node->cmd));
}
