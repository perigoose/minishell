#include "minishell.h"

static t_token	*new_token(void)
{
	t_token	*new;

	new = xcalloc(1, sizeof(t_token));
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

static void	lex_one_token(char **line, t_token **tokens)
{
	t_token	*new;

	new = new_token();
	if (!try_unsupported_fd(line, new) && !try_operator(line, new))
		lex_word(line, new);
	add_token_back(tokens, new);
}

void	lexer(char *line, t_token **tokens)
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
		lex_one_token(&line, tokens);
	}
}
