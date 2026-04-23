#include "minishell.h"

int	exec_and(t_node *node, t_sh *sh)
{
	int	status;

	status = exec_node(node->left, sh);
	if (!status)
		status = exec_node(node->right, sh);
	return (status);
}

int	exec_or(t_node *node, t_sh *sh)
{
	int	status;

	status = exec_node(node->left, sh);
	if (status)
		status = exec_node(node->right, sh);
	return (status);
}
