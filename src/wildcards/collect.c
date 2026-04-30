/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evaristegalois <lrussier@student.42belgiu  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 12:34:25 by evaristegaloi     #+#    #+#             */
/*   Updated: 2026/04/30 13:00:05 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Split pattern at last '/' into dir_path + base.
// "" for cwd: prevents "./foo.c" prefix in results.
static int	split_pattern(char *pattern, char **dir_path, char **base)
{
	char	*last_slash;

	last_slash = ft_strrchr(pattern, '/');
	if (!last_slash)
	{
		*dir_path = ft_strdup("");
		*base = ft_strdup(pattern);
	}
	else
	{
		*dir_path = ft_substr(pattern, 0, last_slash - pattern + 1);
		*base = ft_strdup(last_slash + 1);
	}
	if (!*dir_path || !*base)
		return (free(*dir_path), free(*base), 0);
	return (1);
}

// Returns ["pattern"] when pattern matches nothing (bash literal fallback)
static char	**make_literal_matches(char *pattern)
{
	char	**matches;

	matches = ft_calloc(2, sizeof(char *));
	if (!matches)
		return (NULL);
	matches[0] = ft_strdup(pattern);
	if (!matches[0])
		return (free(matches), NULL);
	return (matches);
}

static char	**collect_matches(char *dir_path, char *base, int count)
{
	char	**matches;

	matches = ft_calloc(count + 1, sizeof(char *));
	if (!matches)
		return (NULL);
	if (!fill_matches(dir_path, base, matches, count))
		return (free_array(matches), NULL);
	sort_matches(matches, count);
	return (matches);
}

char	**get_wildcard_matches(char *pattern)
{
	char	*dir_path;
	char	*base;
	char	**matches;
	int		count;

	if (!split_pattern(pattern, &dir_path, &base))
		return (NULL);
	count = count_matches(dir_path, base);
	if (count == 0)
		matches = make_literal_matches(pattern);
	else
		matches = collect_matches(dir_path, base, count);
	free(dir_path);
	free(base);
	return (matches);
}
