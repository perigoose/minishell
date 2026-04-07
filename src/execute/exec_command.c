/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_command.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 15:31:04 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/03 15:33:22 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_command(t_node *node, t_shell *shell)
{
	pid_t	pid;
	int		status;

	expand_argv(node->cmd, shell);
	if (is_pure_assignement(node->cmd))
	{
		exec_pure_assignements(node->cmd, shell);
		return (0);
	}
	// TODO: mieux comprendre la logique du argv et avoir qqch de plus clean pour check que c'est non nul
	if (node->cmd->argv && node->cmd->argv[0] && is_builtin(node->cmd->argv[0]))
		return (exec_builtin_parent(node->cmd, shell));
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
		executor_child(node->cmd, shell);
	sig_sigint_ignore();
	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
