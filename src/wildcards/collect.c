/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collect.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:10:26 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:25:23 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Split pattern at last '/' into dir + base (dir "" -> cwd)
static int	split_pattern(char *pattern, char **dir, char **base)
{
	char	*last_slash;

	last_slash = ft_strrchr(pattern, '/');
	if (!last_slash)
	{
		*dir = ft_strdup("");
		*base = ft_strdup(pattern);
	}
	else
	{
		*dir = ft_substr(pattern, 0, last_slash - pattern + 1);
		*base = ft_strdup(last_slash + 1);
	}
	if (!*dir || !*base)
		return (free(*dir), free(*base), 0);
	return (1);
}

// Literal fallback: return ['pattern', NULL] when no match found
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

// Allocate, fill, and sort the matches array
static char	**collect_matches(char *dir, char *base, int cnt)
{
	char	**matches;

	matches = ft_calloc(cnt + 1, sizeof(char *));
	if (!matches)
		return (NULL);
	if (!fill_matches(dir, base, matches, cnt))
		return (ft_arrfree(matches), NULL);
	sort_matches(matches, cnt);
	return (matches);
}

// Public entry: returns sorted matches for pattern (or 'pattern' if no match)
char	**get_wildcard_matches(char *pattern)
{
	char	*dir;
	char	*base;
	char	**matches;
	int		cnt;

	if (!split_pattern(pattern, &dir, &base))
		return (NULL);
	cnt = cnt_matches(dir, base);
	if (cnt == 0)
		matches = make_literal_matches(pattern);
	else
		matches = collect_matches(dir, base, cnt);
	free(dir);
	free(base);
	return (matches);
}
