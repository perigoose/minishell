/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:24:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/13 17:01:46 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		exec_pipeline(t_node *node, t_shell *shell);
int		exec_and(t_node *node, t_shell *shell);
int		exec_node(t_node *node, t_shell *shell);
void	collect_cmds(t_node *node, t_list **cmd_list);

// └── |
//     ├── &&  L
//     │   ├──  grep -R TODO src [> out.log][2> err.log]  L
//     │   └──  echo TODO trouvés [>> out.log]  R
//     └── |  R
//         ├──  echo Aucun TODO [> out.log]  L
//         └──  echo grep a échoué [>> err.log]  R


// echo 1 && echo 2 | echo 3 | echo 4

// --- AST ---

// └── &&
//     ├──  echo 1
//     └── |
//         ├── |
//         │   ├──  echo 2
//         │   └──  echo 3
//         └──  echo 4


void	collect_cmds(t_node *node, t_list **cmd_list)
{
	if (!node)
		return ;
	if (node->type == NODE_PIPE)
	{
		collect_cmds(node->left, cmd_list);
		collect_cmds(node->right, cmd_list);
	}
	if (node->type == NODE_CMD)
			ft_lstadd_back(cmd_list, ft_lstnew(node->cmd));
}


// [2, 3, 4]
int	exec_pipeline(t_node *node, t_shell *shell)
{
	t_list	*cmd_list;
	int		prev_pipe_read;
	int		fd[2];
	pid_t	pid[2];

	cmd_list = NULL;
	prev_pipe_read = -1;
	collect_cmds(node, &cmd_list);
	while(cmd_list)
	{
		if (pipe(fd) == -1)
			stub_error();
		pid[0] = fork();
		if (pid[0] == -1)
			stub_error();
		if (pid[0] == 0)
			child


		pid[1] = fork();





	}
}

int	exec_and(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = exec_node(node->left, shell);
	if (!exit_status)
		exit_status = exec_node(node->right, shell);
	return (exit_status);
}

int	exec_or(t_node *node, t_shell *shell)
{
	int	exit_status;

	exit_status = exec_node(node->left, shell);
	if (exit_status) // or >= 1
		exit_status = exec_node(node->right, shell);
	return (exit_status);
}

// return exit_status (0, 1, 127)
// double pointer on node seulement si je dois le modifier ?
int	exec_node(t_node *node, t_shell *shell)
{
	if (!node)
		return (1); // is it fine ?
	if (node->type == NODE_AND)
		return (exec_and(node, shell));
	else if (node->type == NODE_OR)
		return (exec_or(node, shell));
	else if (node->type == NODE_PIPE)
		return (exec_pipeline(node, shell));
	// else if (node->type == NODE_CMD)
	// 	return (exec_simple_cmd(node, shell));
	else
		return (1);

}
