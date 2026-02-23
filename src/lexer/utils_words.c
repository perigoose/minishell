/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils_words.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:17:51 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 11:21:50 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Handle SQ inside DQ (and the contrary)
// TODO: check if I want to keep MAX_TOKEN_SIZE (if so, probably apply it to other tokens as well ?)
void	is_quoted(char **line, t_token *new)
{
	int		i;
	char	quote;
	char	buf[MAX_TOKEN_SIZE];

	if (**line == '\'')
		new->type = SINGLE_QUOTED;
	else if (**line == '\"')
		new->type = DOUBLE_QUOTED;
	else
		return ;
	quote = *(*line)++;
	i = 0;
	while (**line && **line != quote && i < MAX_TOKEN_SIZE)
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	// PB: ajouter if (**line == quote) ?
	// car que se passe-t-il en cas de end of line ? genre de heredoc / multiline ? Invalid input ?
	(*line)++;
	new->content = ft_strdup(buf);
}

void	is_word(char **line, t_token *new)
{
	int		i;
	char	buf[MAX_TOKEN_SIZE];

	if (!new->type)
	{
		i = 0;
		while (**line && **line != ' ' && !is_operator(**line) && i < MAX_TOKEN_SIZE - 1)
			buf[i++] = *(*line)++;
		buf[i] = '\0';
		new->type = WORD;
		new->content = ft_strdup(buf);
	}
}
