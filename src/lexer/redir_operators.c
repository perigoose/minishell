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

int	try_heredoc(char **line, t_token *token)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) == '<')
	{
		token->type = HEREDOC;
		token->content = ft_strdup("<<");
		// TODO: check value validity here or later (?)
		token->fd = **line - '0';
		*line += 3;
		return (1);
	}
	else if (**line == '<' && *(*line + 1) == '<')
	{
		token->type = HEREDOC;
		token->content = ft_strdup("<<");
		// peut-etre que je devrais definir le fd ici aussi pour la simplicite ?
		// mais je crois que non dans le code on a besoin de savoir qui n'avait pas de fd indique
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_redir_in(char **line, t_token *token)
{
	if (ft_isdigit(**line) && *(*line + 1) == '<' && *(*line + 2) != '<')
	{
		token->type = REDIR_IN;
		token->content = ft_strdup("<");
		// TODO: check value validity here or later (?)
		token->fd = **line - '0';
		*line += 2;
		return (1);
	}
	else if (**line == '<' && *(*line + 1) != '<')
	{
		token->type = REDIR_IN;
		token->content = ft_strdup("<");
		(*line)++;
		return (1);
	}
	return (0);
}

int	try_append(char **line, t_token *token)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) == '>')
	{
		token->type = APPEND;
		token->content = ft_strdup(">>");
		// TODO: check value validity here or later (?)
		token->fd = **line - '0';
		*line += 3;
		return (1);
	}
	else if (**line == '>' && *(*line + 1) == '>')
	{
		token->type = APPEND;
		token->content = ft_strdup(">>");
		*line += 2;
		return (1);
	}
	return (0);
}

int	try_redir_out(char **line, t_token *token)
{
	if (ft_isdigit(**line) && *(*line + 1) == '>' && *(*line + 2) != '>')
	{
		token->type = REDIR_OUT;
		token->content = ft_strdup(">");
		// TODO: check value validity here or later (?)
		token->fd = **line - '0';
		*line += 2;
		return (1);
	}
	else if (**line == '>' && *(*line + 1) != '>')
	{
		token->type = REDIR_OUT;
		token->content = ft_strdup(">");
		(*line)++;
		return (1);
	}
	return (0);
}
