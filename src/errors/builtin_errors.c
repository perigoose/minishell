/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_errors.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:54:05 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 15:54:05 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: mutualize with exit function ?
int	err_cd_too_many_arguments(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putendl_fd("cd: too many arguments", 2);
	return (2);
}

// TODO: find a better name
int	err_cd_perror(char **argv, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putstr_fd("cd: ", 2);
	perror(argv[1]);
	return (1);
}

void	*err_cd_null_directory(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putendl_fd("cd: null directory", 2);
	return (NULL);
}
