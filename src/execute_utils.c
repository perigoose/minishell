/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 09:44:36 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 09:44:52 by lrussier         ###   ########.fr       */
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

