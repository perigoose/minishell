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

static void	init_fd_org(t_redir *redir, t_token *token)
{
	if (redir->type == REDIR_IN || redir->type == HEREDOC)
		redir->fd_org = 0;
	if (redir->type == REDIR_OUT || redir->type == APPEND)
		redir->fd_org = 1;
	if (token->fd >= 0)
		redir->fd_org = token->fd;
}

static t_redir	*new_redir(t_token *token)
{
	t_redir	*redir;

	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = token->type;
	init_fd_org(redir, token);
	redir->file = ft_strdup(token->next->content);
	if (!redir->file)
		return (free(redir), NULL);
	redir->hdc_fd = -1;
	redir->is_eof_quoted = is_quoted(token->next->segments);
	redir->hdc_start_line = 0;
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

int	add_redir_to_cmd(t_cmd *cmd, t_token **token)
{
	t_redir	*redir;

	redir = new_redir(*token);
	if (!redir)
		return (0);
	redir_add_back(cmd, redir);
	*token = (*token)->next->next;
	return (1);
}
