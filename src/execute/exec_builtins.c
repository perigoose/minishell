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

int	is_builtin(char *cmd)
{
	int			i;
	const char	*builtins[8];

	if (!cmd)
		return (0);
	builtins[0] = "echo";
	builtins[1] = "cd";
	builtins[2] = "pwd";
	builtins[3] = "export";
	builtins[4] = "unset";
	builtins[5] = "env";
	builtins[6] = "exit";
	builtins[7] = NULL;
	i = 0;
	while (builtins[i])
	{
		if (!ft_strcmp(cmd, builtins[i]))
			return (1);
		i++;
	}
	return (0);
}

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

int	run_builtin_func(t_cmd *cmd, t_shell *shell)
{
	if (!ft_strncmp("echo", cmd->argv[0], 5))
		builtin_echo(cmd, shell);
	else if (!ft_strncmp("cd", cmd->argv[0], 5))
		builtin_cd(cmd, shell);
	else if (!ft_strncmp("pwd", cmd->argv[0], 5))
		builtin_pwd(cmd, shell);
	else if (!ft_strncmp("export", cmd->argv[0], 5))
		builtin_export(cmd, shell);
	else if (!ft_strncmp("unset", cmd->argv[0], 5))
		builtin_unset(cmd, shell);
	else if (!ft_strncmp("env", cmd->argv[0], 5))
		builtin_env(cmd, shell);
	else if (!ft_strncmp("exit", cmd->argv[0], 5))
		builtin_exit();
	return (1);
}

int	exec_builtin(t_shell *shell, char **argv)
{
	if (!argv || !argv[0])
		return (0);
	if (!ft_strcmp(argv[0], "echo"))
		return (builtin_echo(shell, argv));
	if (!ft_strcmp(argv[0], "pwd"))
		return (builtin_pwd(shell));
	if (!ft_strcmp(argv[0], "env"))
		return (builtin_env(shell));
	if (!ft_strcmp(argv[0], "export"))
		return (builtin_export(shell, argv));
	if (!ft_strcmp(argv[0], "unset"))
		return (builtin_unset(shell, argv));
	if (!ft_strcmp(argv[0], "exit"))
		return (builtin_exit(shell, argv));
	if (!ft_strcmp(argv[0], "cd"))
		return (builtin_cd(shell, argv));
	return (-1);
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
