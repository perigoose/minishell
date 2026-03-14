/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_errors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 12:39:01 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/14 13:22:53 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_cmd_not_found(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": command not found", 2);
	exit(127);
}

void	err_cmd_is_dir(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": Is a directory", 2);
	exit(126);
}

void	err_cmd_no_such_file(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": No such file or directory", 2);
	exit(127);
}

void	err_cmd_no_permission(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": Permission denied", 2);
	exit(126);
}
