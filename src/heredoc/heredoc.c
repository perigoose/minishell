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

static int	prepare_hdc(t_redir *redir, t_sh *sh)
{
	if (sh->is_interactive)
		return (prepare_hdc_interactive(redir, sh));
	return (prepare_hdc_non_interactive(redir, sh));
}

int	collect_hdc(t_node *node, t_sh *sh)
{
	t_redir	*redir;

	if (!node)
		return (1);
	if (node->type == NODE_CMD)
	{
		redir = node->cmd->redirs;
		while (redir)
		{
			if (redir->type == HEREDOC && !prepare_hdc(redir, sh))
				return (0);
			redir = redir->next;
		}
		return (1);
	}
	if (!collect_hdc(node->left, sh))
		return (0);
	return (collect_hdc(node->right, sh));
}
