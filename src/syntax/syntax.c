/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 18:20:47 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:25:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_valid_before_lparen(t_token *prev)
{
	return (!prev
		|| prev->type == AND
		|| prev->type == OR
		|| prev->type == LEFT_PAREN);
}

static int	is_valid_after_rparen(t_token *next)
{
	return (!next
		|| next->type == AND
		|| next->type == OR
		|| next->type == RIGHT_PAREN);
}

static int	check_pair(t_token *prev, t_token *token, char *line, t_sh *sh)
{
	t_token	*next;

	next = token->next;
	if (token->type == INVALID)
	{
		if (ft_isdigit(token->content[0]))
			return (err_syntax_unsupported_fd(token, sh));
		return (err_syntax_invalid_token(token, sh));
	}
	if (is_redir(token->type) && (!next || next->type != WORD))
		return (err_syntax(next, line, sh));
	if (is_ctrl_op(token->type) && (!next || is_ctrl_op_or_rparen(next->type)))
		return (err_syntax(next, line, sh));
	if (token->type == LEFT_PAREN)
	{
		if (!next || is_ctrl_op_or_rparen(next->type))
			return (err_syntax(next, line, sh));
		if (!is_valid_before_lparen(prev))
			return (err_syntax_paren_usage(sh));
	}
	if (token->type == RIGHT_PAREN && !is_valid_after_rparen(next))
		return (err_syntax_paren_usage(sh));
	return (1);
}

static int	check_paren_balance(t_token *tokens, char *line, t_sh *sh)
{
	int	depth;

	depth = 0;
	while (tokens)
	{
		if (tokens->type == LEFT_PAREN)
			depth++;
		else if (tokens->type == RIGHT_PAREN && --depth < 0)
			return (err_syntax(tokens, line, sh));
		tokens = tokens->next;
	}
	if (depth != 0)
		return (err_syntax(NULL, line, sh));
	return (1);
}

int	syntax_check(t_token *tokens, char *line, t_sh *sh)
{
	t_token	*prev;

	if (!tokens)
		return (1);
	if (is_ctrl_op_or_rparen(tokens->type))
		return (err_syntax(tokens, line, sh));
	if (!check_paren_balance(tokens, line, sh))
		return (0);
	prev = NULL;
	while (tokens)
	{
		if (!check_pair(prev, tokens, line, sh))
			return (0);
		prev = tokens;
		tokens = tokens->next;
	}
	return (1);
}
