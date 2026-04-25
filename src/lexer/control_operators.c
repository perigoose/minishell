/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control_operators.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:14:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:53:00 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	try_pipe(char **line, t_token *token)
{
	if (**line == '|' && *(*line + 1) != '|')
	{
		token->type = PIPE;
		token->content = ft_strdup("|");
		(*line)++;
		return (1);
	}
	return (0);
}

int	try_or(char **line, t_token *token)
{
	if (**line == '|' && *(*line + 1) == '|')
	{
		token->type = OR;
		token->content = ft_strdup("||");
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_and(char **line, t_token *token)
{
	if (**line == '&' && *(*line + 1) == '&')
	{
		token->type = AND;
		token->content = ft_strdup("&&");
		*line += 2;
		return (1);
	}
	if (**line == '&')
	{
		token->type = INVALID;
		token->content = ft_strdup("&");
		(*line)++;
		return (1);
	}
	return (0);
}

int	try_paren(char **line, t_token *token)
{
	if (**line == '(')
	{
		token->type = LEFT_PAREN;
		token->content = ft_strdup("(");
		(*line)++;
		return (1);
	}
	else if (**line == ')')
	{
		token->type = RIGHT_PAREN;
		token->content = ft_strdup(")");
		(*line)++;
		return (1);
	}
	return (0);
}
