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
static int	check_token_pair(t_token *token, t_token *next, char *line, t_shell *shell)
{
	if (token->type == INVALID)
		return (err_syntax_unsupported_character(token, shell), 0);
	if (is_redir_token(token->type))
		if (!next || next->type != WORD)
			return (err_syntax(next, line, shell), 0);
	if (is_control_operator_token(token->type))
		if (!next || is_control_operator_or_rparen_token(next->type))
			return (err_syntax(next, line, shell), 0);
	if (token->type == LEFT_PAREN && next && next->type == RIGHT_PAREN)
		return (err_syntax(next, line, shell), 0);
	return (1);
}

int	syntax_check(t_token *tokens, char *line, t_shell *shell)
{
	if (!tokens)
		return (1);
	// TODO: peut pas etre check directement dans la fonction suivante ?
	if (is_control_operator_or_rparen_token(tokens->type))
	{
		err_syntax(tokens, line, shell);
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
