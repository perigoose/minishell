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
		new = new_token();
		is_pipe(&line, new);
		is_or(&line, new);
		is_and(&line, new);
		is_redir_in(&line, new);
		is_heredoc(&line, new);
		is_redir_out(&line, new);
		is_append(&line, new);
		is_paren(&line, new);
		read_word_token(&line, new);
		add_token_back(&tokens, new);
	}
	return (tokens);
}
