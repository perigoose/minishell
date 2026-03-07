#include "minishell.h"

void	is_pipe(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) != '|')
	{
		new->type = PIPE;
		(*line)++;
	}
}

void	is_or(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) == '|')
	{
		new->type = OR;
		*line += 2;
	}
}

void	is_and(char **line, t_token *new)
{
	if (**line == '&' && *(*line + 1) == '&')
	{
		new->type = AND;
		*line += 2;
	}
}

void	is_paren(char **line, t_token *new)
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
