/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 15:54:05 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:32:31 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: on est bien au niveau du code de retour ou peut mieux faire?
void	*err_cd_null_directory(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("cd: null directory", 2);
	return (NULL);
}

// TODO: find a better name
int	err_cd_perror(char **argv, t_shell *shell)
{
	print_error_prefix(shell);
	ft_putstr_fd("cd: ", 2);
	perror(argv[1]);
	return (1);
}

int	err_cd_too_many_arguments(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("cd: too many arguments", 2);
	return (2);
}
