/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 09:18:14 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 11:46:13 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_echo(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

int	builtin_cd(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

int	builtin_pwd(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

int	builtin_export(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

int	builtin_unset(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

int	builtin_env(t_cmd *cmd, t_shell *shell)
{
	(void)shell;
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putstr_fd(" not implemented yet\n", 2);
	return (1);
}

// NOTE: exit() has to handle custom exit codes ("exit 42")
int	builtin_exit(void)
{
	ft_putstr_fd("exit\n", 2);
	exit(0);
}
