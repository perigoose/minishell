/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:05:17 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*new_token(void)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->type = 0;
	new->content = NULL;
	new->segments = NULL;
	new->next = NULL;
	return (new);
}

static void	add_token_back(t_token **tokens, t_token *new)
{
	t_token	*tmp;

	if (!*tokens)
	{
		*tokens = new;
		return ;
	}
	tmp = *tokens;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	identify_token_type(char **line, t_token *token)
{
	is_pipe(line, token);
	is_or(line, token);
	is_and(line, token);
	is_redir_in(line, token);
	is_heredoc(line, token);
	is_redir_out(line, token);
	is_append(line, token);
	is_paren(line, token);
	read_word_token(line, token);
}

t_token	*lexer(char *line)
{
	t_token	*tokens;
	t_token	*new;

	tokens = NULL;
	while (*line)
	{
		if (*line == ' ')
		{
			line++;
			continue ;
		}
		if (*line == '#')
			break ;
		new = new_token();
		identify_token_type(&line, new);
		add_token_back(&tokens, new);
	}
	return (tokens);
}
