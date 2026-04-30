/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:54:45 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/25 10:54:48 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Replace redir->file with its variable-expanded value
static int	expand_variables_in_file(t_redir *redir, t_sh *sh)
{
	char	*expanded;

	expanded = expander(redir->file, sh);
	if (!expanded)
		return (0);
	free(redir->file);
	redir->file = expanded;
	return (1);
}

// Replace redir->file with the matched filename (error if multiple matches)
static int	expand_wildcards_in_file(t_redir *redir, t_sh *sh)
{
	char	**matches;
	char	*dup;
	int		len;

	matches = get_wildcard_matches(redir->file);
	if (!matches)
		return (0);
	len = ft_arrlen(matches);
	if (len > 1)
		return (free_array(matches), err_redir_ambiguous(redir, sh), 0);
	if (len == 1)
	{
		dup = ft_strdup(matches[0]);
		if (!dup)
			return (free_array(matches), 0);
		free(redir->file);
		redir->file = dup;
	}
	free_array(matches);
	return (1);
}

// Expand variables and wildcards in redir->file (in this order)
int	expand_redir_file(t_redir *redir, t_sh *sh)
{
	if (!expand_variables_in_file(redir, sh))
		return (0);
	if (!expand_wildcards_in_file(redir, sh))
		return (0);
	return (1);
}
