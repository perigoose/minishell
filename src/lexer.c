/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/10 19:13:02 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == '&' || c == '(' || c == ')')
		return (1);
	return (0);
}

void	add_token(t_token **tokens, t_token *new)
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

// TODO: Handle all syntax errors (incl. ; and \)
// Que se passe-t-il en cas de caracteres speciaux (e.g. saut de ligne \n)
t_token	*extract_operator(char **line)
{
	t_token	*op;	

	op = malloc(sizeof(t_token));
	if (**line == '|')
	{
		(*line)++;
		if (**line == '|')
		{
			op->type = OR;
			(*line)++;
		}
		else
			op->type = PIPE;
	}
	else if (**line == '&')
	{
		(*line)++;
		if (**line == '&')
		{
			op->type = AND;
			(*line)++;
		}
	}
	else if (**line == '<')
	{
		(*line)++;
		if (**line == '<')
		{
			op->type = HEREDOC;
			(*line)++;
		}
		else
			op->type = REDIR_IN;
	}
	else if (**line == '>')
	{
		(*line)++;
		if (**line == '>')
		{
			op->type = REDIR_OUT;
			(*line)++;
		}
		else
			op->type = APPEND;
	}
	else if (**line == '(')
	{
		(*line)++;
		op->type = LEFT_PAREN;
	}
	else if (**line == ')')
	{
		(*line)++;
		op->type = RIGHT_PAREN;
	}
	op->content = NULL;
	op->next = NULL;
	return (op);
}

t_token	*extract_word(char **line)
{
	char	buf[MAX_TOKEN_SIZE];
	int		i;
	t_token	*word;	

	i = 0;
	while (**line && **line != ' ' && !is_operator(**line) && i < MAX_TOKEN_SIZE - 1)
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	word = malloc(sizeof(t_token));
	word->type = WORD;
	word->content = ft_strdup(buf);
	word->next = NULL;
	return (word);
}

// TODO: Handle SQ inside DQ (and the contrary)
t_token	*extract_quoted(char **line, char quote)
{
	char	buf[MAX_TOKEN_SIZE];
	int		i;
	t_token	*word;

	i = 0;
	(*line)++;
	while (**line && **line != quote && i < MAX_TOKEN_SIZE)
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	(*line)++;
	word = malloc(sizeof(t_token));
	if (quote == '\'')
		word->type = SINGLE_QUOTED;
	else
		word->type = DOUBLE_QUOTED;
	word->content = ft_strdup(buf);
	word->next = NULL;
	return (word);
}

t_token	*lexer(char *line)
{
	t_token	*tokens;

	tokens = NULL;
	// Maybe: Add a function that says "Minishell does not support character X (e.g. \ or ;)" as an (syntax?) error
	while (*line)
	{
		if (*line == ' ')
		{
			line++;
			continue ;
		}
		if (is_operator(*line))
			add_token(&tokens, extract_operator(&line));
		else if (*line == '\'')
			add_token(&tokens, extract_quoted(&line, '\''));
		else if (*line == '\"')
			add_token(&tokens, extract_quoted(&line, '\"'));
		else
			add_token(&tokens, extract_word(&line));
	}
	return (tokens);
}
