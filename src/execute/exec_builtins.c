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
	return (!ft_strcmp("echo", cmd_name)
		|| !ft_strcmp("cd", cmd_name)
		|| !ft_strcmp("pwd", cmd_name)
		|| !ft_strcmp("export", cmd_name)
		|| !ft_strcmp("unset", cmd_name)
		|| !ft_strcmp("env", cmd_name)
		|| !ft_strcmp("exit", cmd_name));
}

static int	executor_builtin(t_cmd *cmd, t_shell *shell)
{
	if (!ft_strcmp("echo", cmd->argv[0]))
		return (my_echo(cmd->argv));
	else if (!ft_strcmp("cd", cmd->argv[0]))
		return (my_cd(cmd, shell));
	else if (!ft_strcmp("pwd", cmd->argv[0]))
		return (my_pwd());
	else if (!ft_strcmp("export", cmd->argv[0]))
		return (my_export(cmd->argv, shell));
	else if (!ft_strcmp("unset", cmd->argv[0]))
		return (my_unset(cmd->argv, shell));
	else if (!ft_strcmp("env", cmd->argv[0]))
		return (my_env(shell));
	else if (!ft_strcmp("exit", cmd->argv[0]))
		return (my_exit(cmd->argv, shell));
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
