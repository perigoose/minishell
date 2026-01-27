/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 17:52:33 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == '&' || c == '(' || c == ')')
		return (1);
	return (0);
}

void	add_token(t_token *tokens, t_token *new)
{
	if (!tokens)
	{
		tokens = new;
		return ;
	}
	tokens->next = new;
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

   ls -l '/Applications/Alfred 5.app/' || (    echo -n coucou && env)
*/

void	init_token(t_token *word)
{
	word->content = NULL;
	word->type = NULL;
	word->next = NULL;
}

void	add_char_to_token(t_token *word, char c)
{
	if 
}


t_token	*extract_word(char *line)
{
	t_token	word;	

	while (*line != ' ' && !is_operator(*line))		
		add_char_to_token(&word, *line);


}

void	lexer(char *line)
{
	t_token	*tokens;

	tokens = NULL;
	// Maybe: Add a function that says "Minishell does not support character X (e.g. \ or ;)" as an (syntax?) error
	while (*line)
	{
		if (*line == ' ')
			line++;
		if (is_operator(*line))
			add_token(tokens, extract_operator(line));
		else
			add_token(tokens, extract_word(line));
		line++;
	}
}
