/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 14:41:42 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 14:41:42 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_segments(t_segment *segments)
{
	t_segment	*tmp;

	while (segments)
	{
		tmp = segments->next;
		free(segments->str);
		free(segments);
		segments = tmp;
	}
}

static void	free_segment_array(t_segment **segment_array)
{
	t_segment	**tmp;

	if (!segment_array)
		return ;
	tmp = segment_array;
	while (*segment_array)
		free_segments(*segment_array++);
	free(tmp);
}

static void	free_redirs(t_redir *redirs)
{
	t_redir	*tmp;

	while (redirs)
	{
		tmp = redirs->next;
		free(redirs->file);
		if (redirs->heredoc_fd != -1)
			close(redirs->heredoc_fd);
		free(redirs);
		redirs = tmp;
	}
}

void	free_cmd(t_cmd *cmd)
{
	free_array(cmd->argv);
	free_array(cmd->assigns);
	free_redirs(cmd->redirs);
	free_segment_array(cmd->seg_array);
	free(cmd);
}
