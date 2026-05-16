/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   words.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:17:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:22:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	lex_quoted_segment(char **line, t_token *token, t_sh *sh)
{
	char			quote;
	t_quote_type	qtype;
	int				i;
	char			buf[BUF_SIZE];
	t_segment		*new;

	quote = *(*line)++;
	if (quote == '\'')
		qtype = SINGLE_QUOTED;
	else
		qtype = DOUBLE_QUOTED;
	i = 0;
	while (**line && **line != quote && i <= BUF_SIZE - 2)
		buf[i++] = *(*line)++;
	if (**line != quote)
		err_syntax_missing_quote(quote, sh);
	(*line)++;
	buf[i] = '\0';
	new = new_segment(buf, qtype);
	if (!new)
		return (0);
	add_segment_back(&token->segments, new);
	return (1);
}

static int	lex_unquoted_segment(char **line, t_token *token)
{
	int			i;
	char		buf[BUF_SIZE];
	t_segment	*new;

	i = 0;
	while (**line && !ft_strchr("<>|&() \t'\"", **line) && i <= BUF_SIZE - 2)
	{
		if (**line == ';' || **line == '\\')
		{
			token->type = INVALID;
			token->content = ft_chrtostr(*(*line)++);
			return (token->content != NULL);
		}
		buf[i++] = *(*line)++;
	}
	buf[i] = '\0';
	new = new_segment(buf, UNQUOTED);
	if (!new)
		return (0);
	add_segment_back(&token->segments, new);
	return (1);
}

int	lex_word(char **line, t_token *token, t_sh *sh)
{
	token->type = WORD;
	while (**line && !ft_strchr("<>|&() \t", **line))
	{
		if (**line == '\'' || **line == '"')
		{
			if (!lex_quoted_segment(line, token, sh))
				return (0);
		}
		else
		{
			if (!lex_unquoted_segment(line, token))
				return (0);
			if (token->type == INVALID)
				return (1);
		}
	}
	token->content = join_segments(token->segments);
	return (token->content != NULL);
}
