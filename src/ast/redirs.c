/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 18:00:08 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 18:03:25 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Protect ft_strdup errors
static t_redir	*new_redir(t_token *token)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = token->type;
	redir->next = NULL;
	redir->fd_org = NULL;
	if (token->content)
		redir->fd_org = ft_strdup(token->content);
	redir->fd_dst = ft_strdup(token->next->content);
	return (redir);
}

static void	redir_add_back(t_cmd *cmd, t_redir *new)
{
	t_redir	*last;

	if (!cmd->redirs)
	{
		cmd->redirs = new;
		return ;
	}
	last = cmd->redirs;
	while (last->next)
		last = last->next;
	last->next = new;
}

static int	append_redir(t_cmd *cmd, t_token *token)
{
	t_redir	*redir;

	redir = new_redir(token);
	if (!redir)
		return (0);
	redir_add_back(cmd, redir);
	return (1);
}


int	handle_redir_token(t_cmd *cmd, t_token **token)
{
	if (!(*token)->next || !is_word_or_quoted_token((*token)->next->type))
	// TODO: We'll probably throw a parsing error here (like in bash or zsh)
		return (0);
	if (!append_redir(cmd, *token))
		return (0);
	*token = (*token)->next->next;
	return (1);
}

