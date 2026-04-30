/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:52:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/30 13:00:08 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Concatenate two NULL-terminated string arrays into a new one (deep copy)
static char	**join_arrays(char **arr1, char **arr2)
{
	char	**new;
	char	**ptr;

	new = ft_calloc(ft_arrlen(arr1) + ft_arrlen(arr2) + 1, sizeof(char *));
	if (!new)
		return (NULL);
	ptr = new;
	while (*arr1)
	{
		*ptr = ft_strdup(*arr1);
		if (!*ptr)
			return (free_array(new), NULL);
		ptr++;
		arr1++;
	}
	while (*arr2)
	{
		*ptr = ft_strdup(*arr2);
		if (!*ptr)
			return (free_array(new), NULL);
		ptr++;
		arr2++;
	}
	return (new);
}

// Collect matches for argv[i], decode stars, append to new_argv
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
	*new_argv = join_arrays(*new_argv, matches);
	free_array(tmp);
	free_array(matches);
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
			return (free_array(new_argv), 0);
		i++;
	}
	free_array(cmd->argv);
	cmd->argv = new_argv;
	return (1);
}
