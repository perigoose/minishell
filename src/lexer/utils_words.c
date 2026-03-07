/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_words.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:17:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:14:46 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Peut-on simplifier cette fonction comme la suivante ?
static int	is_operator(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == '&' || c == '(' || c == ')')
		return (1);
	return (0);
}

// TODO: A-t-on besoin de la premiere condition 'c' ?
static int	is_word_char(char c)
{
	return (c && c != ' ' && !is_operator(c) && c != '\'' && c != '"');
}

// TODO: Handle SQ inside DQ (and the opposite)
// TODO: Do we keep MAX_TOKEN_SIZE ? If so, apply it to other tokens as well ?
// TODO: What happens in case of EOL before ending the quotes (Heredocs, multi-line) or invalid input?
static void	read_quoted_segment(char **line, t_token *new)
{
	char			quote;
	int				i;
	char			buf[MAX_TOKEN_SIZE];
	t_quote_type	quote_type;

	quote = *(*line)++;
	if (quote == '\'')
		quote_type = SINGLE_QUOTED;
	else
		quote_type = DOUBLE_QUOTED;
	i = 0;
	while (**line && **line != quote && i < MAX_TOKEN_SIZE - 1)
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	add_word_segment_back(&new->segments, new_word_segment(ft_strdup(buf), quote_type));
}

static void	read_unquoted_segment(char **line, t_token *new)
{
	int		i;
	char	buf[MAX_TOKEN_SIZE];

	i = 0;
	while (is_word_char(**line) && i < MAX_TOKEN_SIZE - 1)
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	add_word_segment_back(&new->segments, new_word_segment(ft_strdup(buf), UNQUOTED));
}

void	read_word_token(char **line, t_token *new)
{
	// Probablement necessaire (comparer avec autres tokens)
	if (new->type)
		return ;
	// Peut-etre pas necessaire ?
	if (!**line || **line == ' ' || is_operator(**line))
		return ;
	new->type = WORD;
	while (**line && **line != ' ' && !is_operator(**line))
	{
		if (**line == '\'' || **line == '"')
			read_quoted_segment(line, new);
		else
			read_unquoted_segment(line, new);
	}
	// Q: Pourquoi on a besoin d'avoir un content et on ne reconstruit pas simplement le mot au moment de l'expansion?
	new->content = join_word_segments(new->segments);
}
