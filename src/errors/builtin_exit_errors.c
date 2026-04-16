/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit_errors.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 11:08:02 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 11:10:45 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_exit_numeric_argument(char *arg, t_shell *shell)
{
	print_error_prefix(shell);
	ft_dprintf(2, "exit: %s: numeric argument required\n", arg);
	return (2);
}

int	err_exit_too_many_arguments(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("exit: too many arguments", 2);
	return (2);
}

