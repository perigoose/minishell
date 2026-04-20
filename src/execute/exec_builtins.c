/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 11:36:12 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/25 11:36:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *cmd_name)
{
	return (!ft_strncmp("echo", cmd_name, 5)
		|| !ft_strncmp("cd", cmd_name, 3)
		|| !ft_strncmp("pwd", cmd_name, 4)
		|| !ft_strncmp("export", cmd_name, 7)
		|| !ft_strncmp("unset", cmd_name, 6)
		|| !ft_strncmp("env", cmd_name, 4)
		|| !ft_strncmp("exit", cmd_name, 5));
}

static int	executor_builtin(t_cmd *cmd, t_shell *shell)
{
	if (!ft_strncmp("echo", cmd->argv[0], 5))
		return (my_echo(cmd->argv));
	else if (!ft_strncmp("cd", cmd->argv[0], 3))
		return (my_cd(shell, cmd));
	else if (!ft_strncmp("pwd", cmd->argv[0], 4))
		return (my_pwd());
	else if (!ft_strncmp("export", cmd->argv[0], 7))
		return (my_export(shell, cmd->argv));
	else if (!ft_strncmp("unset", cmd->argv[0], 6))
		return (my_unset(shell, cmd->argv));
	else if (!ft_strncmp("env", cmd->argv[0], 4))
		return (my_env(shell));
	else if (!ft_strncmp("exit", cmd->argv[0], 5))
		return (my_exit(shell, cmd->argv));
	return (1);
}

// Builtins execute directly in the parent (no fork)
int	exec_builtin_parent(t_cmd *cmd, t_shell *shell)
{
	int	saved_stdin;
	int	saved_stdout;
	int	exit_status;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	// Q: Are we sure this won't alter the existing fds in case of failure?
	if (!handle_redirections(cmd->redirs, shell))
		exit_status = 1;
	else
		exit_status = executor_builtin(cmd, shell);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return (exit_status);
}
