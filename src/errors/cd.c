/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:54:05 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:08:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_cd_chdir(char **argv, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putstr_fd("cd: ", 2);
	perror(argv[1]);
	return (1);
}

int	err_cd_home_not_set(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("cd: HOME not set", 2);
	return (2);
}

void	err_cd_null_directory(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("cd: null directory", 2);
}

int	err_cd_oldpwd_not_set(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("cd: OLDPWD not set", 2);
	return (2);
}

int	err_cd_too_many_arguments(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("cd: too many arguments", 2);
	return (2);
}
