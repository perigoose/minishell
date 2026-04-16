/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 18:20:47 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/15 18:20:47 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: voir si je peux faire plus propre pour renvoyer l'erreur
// 		 mais contraint car on doit avoir la position du token?
// 		 J'ai essaye de return le faulty token mais pas sur que ce soit mieux
// 		 pour la lecture + empeche le cas newline (a checker) ?
static int	check_token_pair(t_token *token, t_token *next, char *line, t_shell *shell)
{
	if (ft_strchr(token->content, '\\') && !is_single_quoted(token->segments))
	{
		err_syntax(token, shell);
		print_error_prefix(shell);
		ft_putendl_fd("special character `\\' is not supported", 2);
		return (0);
	}
	if (ft_strchr(token->content, ';') && !is_single_quoted(token->segments))
	{
		err_syntax(token, shell);
		print_error_prefix(shell);
		ft_putendl_fd("special character `;' is not supported", 2);
		return (0);
	}

	if (is_redir_token(token->type))
	{
		if (!next || next->type != WORD)
		{
			err_syntax(next, shell);
			if (!shell->is_interactive)
				err_syntax_next_all(line, shell);
			return (0);
		}
	}
	if (is_control_operator_token(token->type))
	{
		if (!next || is_control_operator_or_rparen_token(next->type))
		{
			err_syntax(next, shell);
			if (!shell->is_interactive)
				err_syntax_next_all(line, shell);
			return (0);
		}
	}
	if (token->type == LEFT_PAREN && next && next->type == RIGHT_PAREN)
	{
			err_syntax(next, shell);
			if (!shell->is_interactive)
				err_syntax_next_all(line, shell);
			return (0);
	}
	return (1);
}

int	syntax_check(t_token *tokens, char *line, t_shell *shell)
{
	if (!tokens)
		return (1);
	// peut pas etre check directement dans la fonction suivante ?
	if (is_control_operator_or_rparen_token(tokens->type))
	{
		err_syntax(tokens, shell);
		if (!shell->is_interactive)
			err_syntax_next_all(line, shell);
		return (0);
	}
	while (tokens)
	{
		if (!check_token_pair(tokens, tokens->next, line, shell))
			return (0);
		tokens = tokens->next;
	}
	return (1);
}
