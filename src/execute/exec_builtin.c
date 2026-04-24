/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 11:36:12 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/22 15:05:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(char *cmd_name)
{
	return (!ft_strcmp("cd", cmd_name)
		|| !ft_strcmp("echo", cmd_name)
		|| !ft_strcmp("env", cmd_name)
		|| !ft_strcmp("exit", cmd_name)
		|| !ft_strcmp("export", cmd_name)
		|| !ft_strcmp("pwd", cmd_name)
		|| !ft_strcmp("unset", cmd_name));
}

static int	executor_builtin(t_cmd *cmd, t_sh *sh)
{
	if (!ft_strcmp("cd", cmd->argv[0]))
		return (my_cd(cmd, sh));
	else if (!ft_strcmp("echo", cmd->argv[0]))
		return (my_echo(cmd->argv));
	else if (!ft_strcmp("env", cmd->argv[0]))
		return (my_env(sh));
	else if (!ft_strcmp("exit", cmd->argv[0]))
		return (my_exit(cmd->argv, sh));
	else if (!ft_strcmp("export", cmd->argv[0]))
		return (my_export(cmd->argv, sh));
	else if (!ft_strcmp("pwd", cmd->argv[0]))
		return (my_pwd());
	else
		return (my_unset(cmd->argv, sh));
}

static int	save_std_fds(int saved[3])
{
	saved[0] = dup(STDIN_FILENO);
	saved[1] = dup(STDOUT_FILENO);
	saved[2] = dup(STDERR_FILENO);
	if (saved[0] == -1 || saved[1] == -1 || saved[2] == -1)
	{
		close(saved[0]);
		close(saved[1]);
		close(saved[2]);
		return (0);
	}
	return (1);
}

static void	restore_std_fds(int saved[3])
{
	dup2(saved[0], STDIN_FILENO);
	dup2(saved[1], STDOUT_FILENO);
	dup2(saved[2], STDERR_FILENO);
	close(saved[0]);
	close(saved[1]);
	close(saved[2]);
}

int	exec_builtin_parent(t_cmd *cmd, t_sh *sh)
{
	int	saved[3];
	int	status;

	if (!save_std_fds(saved))
		return (err_perror("dup", sh));
	if (!handle_redirections(cmd->redirs, sh))
		status = 1;
	else
		status = executor_builtin(cmd, sh);
	restore_std_fds(saved);
	return (status);
}
