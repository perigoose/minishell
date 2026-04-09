/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir_operators.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 11:16:16 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 15:13:39 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	try_heredoc(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) == '<')
	{
		new->type = HEREDOC;
		new->content = ft_char_to_str(**line);
		*line += 3;
		return (1);
	}
	else if (**line == '<' && *(*line + 1) == '<')
	{
		new->type = HEREDOC;
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_redir_in(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) != '<')
	{
		new->content = ft_char_to_str(**line);
		new->type = REDIR_IN;
		*line += 2;
		return (1);
	}
	else if (**line == '<' && *(*line + 1) != '<')
	{
		new->type = REDIR_IN;
		(*line)++;
		return (1);
	}
	return (0);
}

int	try_append(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) == '>')
	{
		new->type = APPEND;
		new->content = ft_char_to_str(**line);
		*line += 3;
		return (1);
	}
	else if (**line == '>' && *(*line + 1) == '>')
	{
		new->type = APPEND;
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_redir_out(char **line, t_token *new)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) != '>')
	{
		new->type = REDIR_OUT;
		new->content = ft_char_to_str(**line);
		*line += 2;
		return (1);
	}
	else if (**line == '>' && *(*line + 1) != '>')
	{
		new->type = REDIR_OUT;
		(*line)++;
		return (1);
	}
	return (0);
}
