/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   argv.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:09:45 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/25 11:20:22 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Expand a single segment (single-quoted = strdup, else expand variables)
static char	*expand_segment(t_segment *seg, t_sh *sh)
{
	if (seg->quote_type == SINGLE_QUOTED)
		return (ft_strdup(seg->str));
	return (expander(seg->str, sh));
}

// Concatenate all segments of an argv entry, expanding each per quote_type
static char	*expand_segments(t_segment *segs, t_sh *sh)
{
	char	*res;

	res = ft_strdup("");
	while (res && segs)
	{
		res = ft_strjoinfree(res, expand_segment(segs, sh), BOTH);
		segs = segs->next;
	}
	return (res);
}

// Shift argv/seg_array left by 1 starting at index i (removes argv[i])
static void	remove_argv_at(t_cmd *cmd, int i)
{
	free_segments(cmd->seg_array[i]);
	while (cmd->argv[i + 1])
	{
		cmd->argv[i] = cmd->argv[i + 1];
		cmd->seg_array[i] = cmd->seg_array[i + 1];
		i++;
	}
	cmd->argv[i] = NULL;
	cmd->seg_array[i] = NULL;
}

// TODO: check how and why $doesnotexist vs. "$doesnotexist" works
// Replace argv[i] with its expanded value; remove if empty and unquoted
static int	expand_argv_at(t_cmd *cmd, int *i, t_sh *sh)
{
	char	*expanded;

	expanded = expand_segments(cmd->seg_array[*i], sh);
	if (!expanded)
		return (0);
	free(cmd->argv[*i]);
	if (!*expanded && !was_quoted(cmd, *i))
	{
		free(expanded);
		remove_argv_at(cmd, *i);
		return (1);
	}
	cmd->argv[*i] = expanded;
	(*i)++;
	return (1);
}

// TODO: Check: 1st protection seems to be needed for redirs without commands
// Encode quoted stars, expand each argv entry, then expand wildcards
int	expand_argv(t_cmd *cmd, t_sh *sh)
{
	int	i;

	if (!cmd || !cmd->argv)
		return (1);
	i = 0;
	while (cmd->seg_array && cmd->seg_array[i])
		encode_quoted_stars(cmd->seg_array[i++]);
	i = 0;
	while (cmd->argv[i])
		if (!expand_argv_at(cmd, &i, sh))
			return (0);
	return (expand_wildcards_in_cmd(cmd));
}
