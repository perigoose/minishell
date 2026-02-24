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

static int	is_operator(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == '&' || c == '(' || c == ')')
		return (1);
	return (0);
}

// TODO: Handle SQ inside DQ (and the opposite)
// TODO: Do we keep MAX_TOKEN_SIZE ? If so, apply it to other tokens as well ?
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
	// ISSUE: Do we need to add `if (**line == quote)` here ?
	// 	Because what will happen in case of EOL before ending the quotes ?
	// 	Heredocs / multi-line behvior like in bash ?
	// 	Invalid input ?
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
