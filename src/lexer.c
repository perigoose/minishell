/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/28 18:04:54 by lrussier         ###   ########.fr       */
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

/*

typedef enum e_token_type
{
	WORD,			// ls, -la, file.txt
	PIPE,			// |
	AND,			// &&
	OR,				// ||
	LEFT_PAREN,		// (
	RIGHT_PAREN,	// )
	REDIR_IN,		// <
	REDIR_OUT,		// >
	HEREDOC,		// <<
	APPEND			// >>
}	t_token_type;

*/

// ls -l '/Applications/Alfred 5.app/' || (    echo -n coucou && env)

// Pour l'instant, je ne checke pas les erreurs...
t_token	*extract_operator(char **line)
{
	t_token	*op;	

	op = malloc(sizeof(t_token));
	if (**line == '|')
	{
		(*line)++;
		if (*(*line)++ == '|')
			op->type = OR;
		else
			op->type = PIPE;
	}
	else if (**line == '&')
	{
		(*line)++;
		if (*(*line)++ == '&')
			op->type = AND;
	}
	else if (**line == '<')
	{
		(*line)++;
		if (*(*line)++ == '<')
			op->type = HEREDOC;
		else
			op->type = REDIR_IN;
	}
	else if (**line == '>')
	{
		(*line)++;
		if (*(*line)++ == '>')
			op->type = REDIR_OUT; else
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
	// Condition fausse si il y a des quotes !! Des operateurs peuvent alors etre presents
	
	while (**line != ' ' && !is_operator(**line) && i < MAX_TOKEN_SIZE - 1)		
		buf[i++] = *(*line)++;
	buf[i] = '\0';
	word = malloc(sizeof(t_token));
	word->type = WORD;
	word->content = ft_strdup(buf);
	word->next = NULL;
	return(word);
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
			continue;
		}
		if (is_operator(*line))
			add_token(&tokens, extract_operator(&line));
		else
			add_token(&tokens, extract_word(&line));
	}
	return(tokens);
}
