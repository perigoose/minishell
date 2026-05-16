/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   segments_quotes.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 18:17:59 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:22:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
	if (!cmd->seg_array || !cmd->seg_array[i])
		return (0);
	return (is_quoted(cmd->seg_array[i]));
}
