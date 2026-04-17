/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   segments_quotes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 18:17:59 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:17:59 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: refactor segments quotes logic / abstraire
//      -> heredocs
// 		-> variables_expansion
// 		-> wildcard_quotes

int	is_quoted(t_segment *segments)
{
	while (segments)
	{
		if (segments->quote_type != UNQUOTED)
			return (1);
		segments = segments->next;
	}
	return (0);
}

int	was_quoted(t_cmd *cmd, int i)
{
	t_segment	*seg;

	if (!cmd->segment_array || !cmd->segment_array[i])
		return (0);
	seg = cmd->segment_array[i];
	while (seg)
	{
		if (seg->quote_type != UNQUOTED)
			return (1);
		seg = seg->next;
	}
	return (0);
}
