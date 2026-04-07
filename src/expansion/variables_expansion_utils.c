/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variables_expansion_utils.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/04 16:17:29 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/04 16:17:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	was_quoted(t_cmd *cmd, int i)
{
	t_word_segment	*seg;

	if (!cmd->arg_segments || !cmd->arg_segments[i])
		return (0);
	seg = cmd->arg_segments[i];
	while (seg)
	{
		if (seg->quote_type != UNQUOTED)
			return (1);
		seg = seg->next;
	}
	return (0);
}
