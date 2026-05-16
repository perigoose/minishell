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

	new = ft_calloc(1, sizeof(t_token));
	if (!new)
		return (NULL);
	new->type = -1;
	new->fd = -1;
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

static int	lex_one_token(char **line, t_token **tokens, t_sh *sh)
{
	t_token	*new;

	new = new_token();
	if (!new)
		return (0);
	if (!try_unsupported_fd(line, new) && !try_operator(line, new))
		if (!lex_word(line, new, sh))
			return (free_tokens(new), 0);
	if (!new->content)
		return (free_tokens(new), 0);
	add_token_back(tokens, new);
	return (1);
}

int	lexer(char *line, t_token **tokens, t_sh *sh)
{
	*tokens = NULL;
	while (*line)
	{
		if (*line == ' ' || *line == '\t')
		{
			line++;
			continue ;
		}
		if (*line == '#')
			break ;
		if (!lex_one_token(&line, tokens, sh))
			return (free_tokens(*tokens), *tokens = NULL, 0);
	}
	return (1);
}
