/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   control_operators.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:14:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 15:13:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	try_pipe(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) != '|')
	{
		new->type = PIPE;
		(*line)++;
		return (1);
	}
	return (0);
}

int	try_or(char **line, t_token *new)
{
	if (**line == '|' && *(*line + 1) == '|')
	{
		new->type = OR;
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_and(char **line, t_token *new)
{
	if (**line == '&' && *(*line + 1) == '&')
	{
		new->type = AND;
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_paren(char **line, t_token *new)
{
	if (**line == '(')
	{
		new->type = LEFT_PAREN;
		(*line)++;
		return (1);
	}
	else if (**line == ')')
	{
		new->type = RIGHT_PAREN;
		(*line)++;
		return (1);
	}
	return (0);
}
