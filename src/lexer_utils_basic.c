/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils_basic.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:14:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 11:21:50 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_operator(char c)
{
	if (c == '<' || c == '>' || c == '|' || c == '&' || c == '(' || c == ')')
		return (1);
	return (0);
}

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

