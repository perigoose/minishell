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
		|| !ft_strncmp("cd", cmd_name, 5)
		|| !ft_strncmp("pwd", cmd_name, 5)
		|| !ft_strncmp("export", cmd_name, 5)
		|| !ft_strncmp("unset", cmd_name, 5)
		|| !ft_strncmp("env", cmd_name, 5)
		|| !ft_strncmp("exit", cmd_name, 5));
}

// TODO: exit_status surement a mettre a jour pour tout le monde ?
int	run_builtin_func(t_cmd *cmd, t_shell *shell)
{
	if (!ft_strncmp("echo", cmd->argv[0], 5))
		builtin_echo(shell, cmd->argv);
	else if (!ft_strncmp("cd", cmd->argv[0], 5))
		shell->exit_status = builtin_cd(shell, cmd->argv);
	else if (!ft_strncmp("pwd", cmd->argv[0], 5))
		builtin_pwd(shell);
	else if (!ft_strncmp("export", cmd->argv[0], 5))
		builtin_export(shell, cmd->argv);
	else if (!ft_strncmp("unset", cmd->argv[0], 5))
		builtin_unset(shell, cmd->argv);
	else if (!ft_strncmp("env", cmd->argv[0], 5))
		builtin_env(shell);
	else if (!ft_strncmp("exit", cmd->argv[0], 5))
		builtin_exit(shell, cmd->argv);
	return (1);
}

int	exec_builtin_parent(t_cmd *cmd, t_shell *shell)
{
	int	saved_stdin;
	int	saved_stdout;
	int	status;

	saved_stdin = dup(STDIN_FILENO);
	saved_stdout = dup(STDOUT_FILENO);
	// Q: Are we sure this won't alter the existing fds in case of failure?
	if (!handle_redirections(cmd->redirs))
		status = 1;
	else
		status = run_builtin_func(cmd, shell);
	dup2(saved_stdin, STDIN_FILENO);
	dup2(saved_stdout, STDOUT_FILENO);
	close(saved_stdin);
	close(saved_stdout);
	return (status);
}
