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

// TODO: cleanup and rename these functions

void	print_error_prefix(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
}

int	err_syntax(t_token *token, char *line, t_shell *shell)
{
	print_error_prefix(shell);
	ft_putstr_fd("syntax error near unexpected token ", 2);
	if (token)
		ft_dprintf(2, "`%s'\n", token->content);
	else
		ft_putendl_fd("`newline'", 2);
	if (!shell->is_interactive)
	{
		print_error_prefix(shell);
		ft_dprintf(2, "`%s'\n", line);
	}
	return (0);
}

int	err_syntax_invalid_token(t_token *token, t_shell *shell)
{
	print_error_prefix(shell);
	ft_dprintf(2, "special character `%s' is not supported\n", token->content);
	return (0);
}

int	err_syntax_parens_usage(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("parentheses can only group `&&' or `||' expressions", 2);
	return (0);
}

// TODO: Fix with the correct error
int	err_heredoc_tmp(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("heredoc error(TMP)", 2);
	return (2);
}
