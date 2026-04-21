/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 11:01:03 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 11:02:11 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_mish_error_prefix(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
}

int	err_export_invalid_identifier(char *arg, t_shell *shell)
{
	print_mish_error_prefix(shell);
	ft_dprintf(2, "export: `%s': not a valid identifier\n", arg);
	return (1);
}

int	err_perror(char *prefix, t_shell *shell)
{
	print_mish_error_prefix(shell);
	perror(prefix);
	return (1);
}

// TODO: Fix with the correct error
int	err_heredoc_tmp(t_shell *shell)
{
	print_mish_error_prefix(shell);
	ft_putendl_fd("heredoc error(TMP)", 2);
	return (2);
}
