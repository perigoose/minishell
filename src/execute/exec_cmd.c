/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 15:31:04 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/18 16:51:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	exec_cmd(t_cmd *cmd, t_shell *shell)
{
	pid_t	pid;
	int		status;

	expand_argv(cmd, shell);
	if (cmd->argv && !split_assigns(cmd))
		return (1);
	if (cmd->assigns && (!cmd->argv || !cmd->argv[0]))
		return (exec_pure_assign(cmd, shell));
	if (cmd->argv && cmd->argv[0] && is_builtin(cmd->argv[0]))
		return (exec_builtin_parent(cmd, shell));
	pid = fork();
	if (pid == -1)
		return (err_perror("fork", shell));
	if (pid == 0)
		executor_child(cmd, shell);
	sig_sigint_ignore();
	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
