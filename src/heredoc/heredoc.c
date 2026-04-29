/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 12:20:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/02 12:20:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Remplacer countfd sans variable globale?
// 			- exit(line_count) in the child
// 			- we catch it in the parent with WEXITSTATUS(status)
// 			Limit: exit() encodes on 8 bits → max 255 lines (but fine for mish)
// TODO: Rename write_fd to heredoc_fd ?

static int	handle_heredoc(t_redir *redir, t_sh *sh)
{
	if (sh->is_interactive)
		return (handle_heredoc_interactive(redir, sh));
	return (handle_heredoc_non_interactive(redir, sh));
}

int	collect_heredocs(t_node *node, t_sh *sh)
{
	t_redir	*redir;

	if (!node)
		return (1);
	if (node->type == NODE_CMD)
	{
		redir = node->cmd->redirs;
		while (redir)
		{
			if (redir->type == HEREDOC && handle_heredoc(redir, sh) == 0)
				return (0);
			redir = redir->next;
		}
		return (1);
	}
	if (collect_heredocs(node->left, sh) == 0)
		return (0);
	return (collect_heredocs(node->right, sh));
}
