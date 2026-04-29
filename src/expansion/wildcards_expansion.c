/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_expansion.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:52:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/07 16:43:07 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	**join_arrays(char **arr1, char **arr2)
{
	int		len1;
	int		len2;
	int		i;
	char	**new_arr;

	len1 = ft_arrlen(arr1);
	len2 = ft_arrlen(arr2);
	new_arr = ft_calloc(len1 + len2 + 1, sizeof(char *));
	if (!new_arr)
		return (NULL);
	i = 0;
	while (i < len1)
	{
		new_arr[i] = ft_strdup(arr1[i]);
		if (!new_arr[i])
			return (free_array(new_arr), NULL);
		i++;
	}
	while (arr2 && *arr2)
	{
		new_arr[i] = ft_strdup(*arr2);
		if (!new_arr[i])
			return (free_array(new_arr), NULL);
		i++;
		arr2++;
	}
	return (new_arr);
}

int	expand_wildcards_in_cmd(t_cmd *cmd)
{
	int		i;
	int		j;
	char	**new_argv;
	char	**matches;
	char	**tmp;

	if (!cmd || !cmd->argv)
		return (1);
	new_argv = ft_calloc(1, sizeof(char *));
	if (!new_argv)
		return (0);
	i = 0;
	while (cmd->argv[i])
	{
		matches = get_wildcard_matches(cmd->argv[i]);
		if (!matches)
			return (free_array(new_argv), 0);
		j = 0;
		while (matches[j])
			decode_stars(matches[j++]);
		tmp = new_argv;
		new_argv = join_arrays(new_argv, matches);
		free_array(tmp);
		free_array(matches);
		if (!new_argv)
			return (0);
		i++;
	}
	free_array(cmd->argv);
	cmd->argv = new_argv;
	return (1);
}
