#include "minishell.h"

// TODO: edge case `ls ||` and `ls &&` (or `|| ls`)
int	exec_and(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = execute_node(node->left, shell);
	if (!exit_status)
		exit_status = execute_node(node->right, shell);
	return (exit_status);
}

int	exec_or(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = execute_node(node->left, shell);
	if (exit_status)
		exit_status = execute_node(node->right, shell);
	return (exit_status);
}
