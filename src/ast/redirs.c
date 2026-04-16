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

// pipe fd[1] (ecriture) : refcount = 1
//   -> process A se termine, close(fd[1])
//   -> refcount = 0
//   -> kernel marque le pipe "plus d'ecrivain"
//   -> prochain read(fd[0]) retourne 0
//
// Tant que refcount > 0, read() bloque — il attend des données.
// C'est pour ça que dans minishell, si on ne ferme pas le bon côté du pipe
// dans le parent ou l'enfant , ton process se retrouve bloqué indéfiniment.
//
// TODO: utiliser OPEN_MAX/RLIMIT_NOFILE ?

// Cette fonction ne sert meme pas ici
int	is_single_quoted(t_segment *segments)
{
	while (segments)
	{
		if (segments->quote_type == SINGLE_QUOTED)
			return (1);
		segments = segments->next;
	}
	return (0);
}

// If one of its segments is quoted
// TODO: migrer ailleurs?
static int	is_quoted(t_segment *segments)
{
	while (segments)
	{
		if (segments->quote_type != UNQUOTED)
			return (1);
		segments = segments->next;
	}
	return (0);
}

// TODO: Protect ft_strdup errors
static t_redir	*new_redir(t_token *token)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	if (!redir)
		return (NULL);
	redir->type = token->type;
	redir->next = NULL;
	redir->heredoc_fd = -1;
	if (redir->type == REDIR_IN)
		redir->fd_org = 0;
	if (redir->type == REDIR_OUT || redir->type == APPEND)
		redir->fd_org = 1;
	// TODO: peut-etre que le check >= 0 peut arriver directement plus tard ? Ou dans syntax !
	if (token->fd >= 0)
		redir->fd_org = token->fd;
	redir->file = ft_strdup(token->next->content);
	redir->is_eof_quoted = 0;
	if (is_quoted(token->next->segments))
		redir->is_eof_quoted = 1;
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
	if (!(*token)->next || (*token)->next->type != WORD)
	// TODO: We'll probably throw a parsing error here (like in bash or zsh)
		return (0);
	if (!append_redir(cmd, *token))
		return (0);
	*token = (*token)->next->next;
	return (1);
}
