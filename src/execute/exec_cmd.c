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

// TODO: uniformiser le naming des erreurs de malloc... ("exec: fonction" ?)
int	exec_cmd(t_cmd *cmd, t_sh *sh)
{
	pid_t	pid;
	int		status;

	if (!expand_argv(cmd, sh))
		return (err_perror("expand", sh));
	if (cmd->argv && !split_assigns(cmd))
		return (err_perror("split_assigns", sh));
	if ((!cmd->argv || !cmd->argv[0]) && cmd->assigns)
		return (exec_pure_assign(cmd, sh));
	if (cmd->argv && cmd->argv[0] && is_builtin(cmd->argv[0]))
		return (exec_builtin_parent(cmd, sh));
	sig_sigint_ignore();
	pid = fork();
	if (pid == -1)
		return (err_perror("fork", sh));
	if (pid == 0)
		executor_child(cmd, sh);
	waitpid(pid, &status, 0);
	sig_setup_parent_signals();
	return (handle_child_status(status));
}
