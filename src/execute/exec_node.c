#include "minishell.h"

// !node should not happen, but this is defensive programming
int	exec_node(t_node *node, t_sh *sh)
{
	int	status;

	if (!node)
		return (1);
	if (node->type == NODE_AND)
		status = exec_and(node, sh);
	else if (node->type == NODE_OR)
		status = exec_or(node, sh);
	else if (node->type == NODE_PIPE)
		status = exec_pipeline(node, sh);
	else
		status = exec_cmd(node->cmd, sh);
	sh->exit_status = status;
	return (status);
}
