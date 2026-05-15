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

static int	save_redirected_fds(t_redir *redirs, int saved[3])
{
	saved[0] = -1;
	saved[1] = -1;
	saved[2] = -1;
	while (redirs)
	{
		if (saved[redirs->fd_org] == -1)
		{
			saved[redirs->fd_org] = dup(redirs->fd_org);
			if (saved[redirs->fd_org] == -1)
				return (0);
		}
		redirs = redirs->next;
	}
	return (1);
}

static void	restore_redirected_fds(int saved[3])
{
	int	i;

	i = 0;
	while (i < 3)
	{
		// printf("restore fd[%d]=%d\n", i, saved[i]);
		if (saved[i] != -1)
		{
			dup2(saved[i], i);
			close(saved[i]);
		}
		i++;
	}
}

int	exec_builtin_parent(t_cmd *cmd, t_sh *sh)
{
	int	saved[3];
	int	status;

	if (!save_redirected_fds(cmd->redirs, saved))
		return (err_perror("dup", sh));
	if (!handle_redirections(cmd->redirs, sh))
		status = 1;
	else
		status = executor_builtin(cmd, sh);
	restore_redirected_fds(saved);
	return (status);
}
