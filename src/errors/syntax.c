/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 18:32:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:33:09 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_syntax(t_token *token, char *line, t_shell *shell)
{
	print_mish_error_prefix(shell);
	ft_putstr_fd("syntax error near unexpected token ", 2);
	if (token)
		ft_dprintf(2, "`%s'\n", token->content);
	else
		ft_putendl_fd("`newline'", 2);
	if (!shell->is_interactive)
	{
		print_mish_error_prefix(shell);
		ft_dprintf(2, "`%s'\n", line);
	}
	return (0);
}

int	err_syntax_invalid_token(t_token *token, t_shell *shell)
{
	print_mish_error_prefix(shell);
	ft_dprintf(2, "special character `%s' is not supported\n", token->content);
	return (0);
}

int	err_syntax_paren_usage(t_shell *shell)
{
	print_mish_error_prefix(shell);
	ft_putendl_fd("parentheses can only group `&&' or `||' sequences", 2);
	return (0);
}
