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

// Snapshot the heredoc declaration line for err_heredoc_eof.
static int	handle_hdc(t_redir *redir, t_sh *sh)
{
	redir->hdc_start_line = sh->line_number;
	if (sh->is_interactive)
		return (handle_hdc_interactive(redir, sh));
	return (handle_hdc_non_interactive(redir, sh));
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
			if (redir->type == HEREDOC && handle_hdc(redir, sh) == 0)
				return (0);
			redir = redir->next;
		}
		return (1);
	}
	if (!collect_heredocs(node->left, sh))
		return (0);
	return (collect_heredocs(node->right, sh));
}
