/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 14:17:53 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*new_token(void)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->type = -1;
	new->fd = -1;
	new->content = NULL;
	new->segments = NULL;
	new->next = NULL;
	return (new);
}

static void	add_token_back(t_token **tokens, t_token *new)
{
	t_token	*last;

	if (!*tokens)
	{
		*tokens = new;
		return ;
	}
	last = *tokens;
	while (last->next)
		last = last->next;
	last->next = new;
}

static int	try_operator(char **line, t_token *token)
{
	return (try_pipe(line, token)
		|| try_or(line, token)
		|| try_and(line, token)
		|| try_heredoc(line, token)
		|| try_redir_in(line, token)
		|| try_append(line, token)
		|| try_redir_out(line, token)
		|| try_paren(line, token));
}

t_token	*lexer(char *line)
{
	t_token	*tokens;
	t_token	*new;

	tokens = NULL;
	while (*line)
	{
		if (*line == ' ' || *line == '\t')
		{
			line++;
			continue ;
		}
		if (*line == '#')
			break ;
		new = new_token();
		if (!try_operator(&line, new))
			lex_word(&line, new);
		add_token_back(&tokens, new);
	}
	return (tokens);
}
