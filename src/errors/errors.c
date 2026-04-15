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

void	print_error_prefix(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
}

int	err_syntax(t_token *token, t_shell *shell)
{
	print_error_prefix(shell);
	if (token)
		// TODO: regarder pourquoi ca marche sans '\n' a la fin !! a cause de readline ?
		// 		 le test de comparaison de messages d'erreurs devrait le detecter mon ?
		ft_dprintf(2, "syntax error near unexpected token `%s'", token->content);
	else
		ft_putendl_fd("syntax error near unexpected token `newline'", 2);
	return (2);
}

// TODO: see if I merge with the previous function
int	err_syntax_prev(t_token *token, t_shell *shell)
{
	print_error_prefix(shell);
	ft_dprintf(2, "`%s'", token->content);
	return (2);
}

// TODO: Fix with the correct error
int	err_heredoc_tmp(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("heredoc error(TMP)", 2);
	return (2);
}
