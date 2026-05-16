/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 12:39:01 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:09:39 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_cmd_is_dir(char *cmd_name, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: Is a directory\n", cmd_name);
	return (126);
}

int	err_cmd_no_permission(char *cmd_name, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: Permission denied\n", cmd_name);
	return (126);
}

int	err_cmd_no_such_file(char *cmd_name, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: No such file or directory\n", cmd_name);
	return (127);
}

int	err_cmd_not_found(char *cmd_name, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: command not found\n", cmd_name);
	return (127);
}
