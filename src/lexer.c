/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:23:41 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/13 12:47:56 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_operator(char c)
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

static void	is_pipe(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) != '|')
	{
		new->type = PIPE;
		(*line)++;
	}
}

static void	is_or(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) == '|')
	{
		new->type = OR;
		*line += 2;
	}
}

static void	is_and(char **line, t_token *new)
{
	if (**line == '&' && *(*line + 1) == '&')
	{
		new->type = AND;
		*line += 2;
	}
}

static void	is_redir_in(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) != '<')
	{
		new->content = ft_char_to_str(**line);
		new->type = REDIR_IN;
		*line += 2;
	}
	else if (**line == '<' && *(*line + 1) != '<')
	{
		new->type = REDIR_IN;
		*line += 1;
	}
}

static void	is_heredoc(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) == '<')
	{
		new->type = HEREDOC;
		new->content = ft_char_to_str(**line);
		*line += 3;
	}
	else if (**line == '<' && *(*line + 1) == '<')
	{
		new->type = HEREDOC;
		*line += 2;
	}
}

static void	is_redir_out(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) != '>')
	{
		new->type = REDIR_OUT;
		new->content = ft_char_to_str(**line);
		*line += 2;
	}
	else if (**line == '>' && *(*line + 1) != '>')
	{
		new->type = REDIR_OUT;
		*line += 1;
	}
}

static void	is_append(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) == '>')
	{
		new->type = APPEND;
		new->content = ft_char_to_str(**line);
		*line += 3;
	}
	else if (**line == '>' && *(*line + 1) == '>')
	{
		new->type = APPEND;
		*line += 2;
	}
}

static void	is_paren(char **line, t_token *new)
{
	if (**line == '(')
	{
		new->type = LEFT_PAREN;
		(*line)++;
	}
	else if (**line == ')')
	{
		new->type = RIGHT_PAREN;
		(*line)++;
	}
}

// TODO: Handle SQ inside DQ (and the contrary)
// TODO: check if I want to keep MAX_TOKEN_SIZE (if so, probably apply it to other tokens as well ?)
static void	is_quoted(char **line, t_token *new)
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

static void	is_word(char **line, t_token *new)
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

t_token	*new_token(void)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->type = 0;
	new->content = NULL;
	new->next = NULL;
	return (new);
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
		is_quoted(&line, new);
		is_word(&line, new);
		add_token(&tokens, new);
	}
	return (tokens);
}
