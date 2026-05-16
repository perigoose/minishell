/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:10:11 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:10:11 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// 1. Collect matches for argv[i], 2. decode stars, 3. append to new_argv
static int	expand_one_argv_entry(char *arg, char ***new_argv)
{
	char	**matches;
	char	**tmp;
	int		j;

	matches = get_wildcard_matches(arg);
	if (!matches)
		return (0);
	j = 0;
	while (matches[j])
		decode_stars(matches[j++]);
	tmp = *new_argv;
	*new_argv = ft_arrjoin(*new_argv, matches);
	ft_arrfree(tmp);
	ft_arrfree(matches);
	return (*new_argv != NULL);
}

// Expand wildcards in cmd->argv, replacing argv with the expanded version
int	expand_wildcards_in_cmd(t_cmd *cmd)
{
	int		i;
	char	**new_argv;

	if (!cmd || !cmd->argv)
		return (1);
	new_argv = ft_calloc(1, sizeof(char *));
	if (!new_argv)
		return (0);
	i = 0;
	while (cmd->argv[i])
	{
		if (!expand_one_argv_entry(cmd->argv[i], &new_argv))
			return (ft_arrfree(new_argv), 0);
		i++;
	}
	ft_arrfree(cmd->argv);
	cmd->argv = new_argv;
	return (1);
}
