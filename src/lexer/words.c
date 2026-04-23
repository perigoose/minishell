/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   words.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:17:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 15:00:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Error handling:
// 	- I can also put ft_strdup(buf) on a dedicated line
// 	- Error syntax with an else after last quote detection
static void	lex_quoted_segment(char **line, t_token *token)
{
	char			quote;
	int				i;
	char			buf[BUF_SIZE];
	t_quote_type	quote_type;
	t_segment		*new;

	quote = *(*line)++;
	if (quote == '\'')
		quote_type = SINGLE_QUOTED;
	else
		quote_type = DOUBLE_QUOTED;
	i = 0;
	while (**line && **line != quote && i <= BUF_SIZE - 2)
		buf[i++] = *(*line)++;
	if (**line == quote)
		(*line)++;
	buf[i] = '\0';
	new = new_segment(ft_strdup(buf), quote_type);
	add_segment_back(&token->segments, new);
}

static void	lex_unquoted_segment(char **line, t_token *token)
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
			token->content = ft_char_to_str(*(*line)++);
			return ;
		}
		buf[i++] = *(*line)++;
	}
	buf[i] = '\0';
	new = new_segment(ft_strdup(buf), UNQUOTED);
	add_segment_back(&token->segments, new);
}

void	lex_word(char **line, t_token *token)
{
	token->type = WORD;
	while (**line && !ft_strchr("<>|&() \t", **line))
	{
		if (**line == '\'' || **line == '"')
			lex_quoted_segment(line, token);
		else
		{
			lex_unquoted_segment(line, token);
			if (token->type == INVALID)
				return ;
		}
	}
	token->content = join_segments(token->segments);
}
