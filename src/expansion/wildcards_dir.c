/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_dir.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:28:58 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 17:42:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_matches(char *pattern)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	count = 0;
	dir = opendir(".");
	if (!dir)
		return (0);
	entry = readdir(dir);
	while (entry != NULL)
	{
		if (entry->d_name[0] != '.' || pattern[0] == '.')
		{
			if (match_pattern(pattern, entry->d_name))
				count++;
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (count);
}

static char	**fill_matches(char *pattern, char **matches, int count)
{
	DIR				*dir;
	struct dirent	*entry;
	int				i;

	i = 0;
	dir = opendir(".");
	if (!dir)
		return (0);
	entry = readdir(dir);
	while (entry && i < count)
	{
		if (entry->d_name[0] != '.' || pattern[0] == '.')
		{
			if (match_pattern(pattern, entry->d_name))
			{
				matches[i] = ft_strdup(entry->d_name);
				// if (!matches[i])
				// {
				// 	closedir(dir);
				// 	free_array(matches);
				// 	return (NULL);
				// }
				i++;
			}
		}
		entry = readdir(dir);
	}
	matches[i] = NULL;
	closedir(dir);
	return (matches);
}

// no 'n' in this cmp function like ft_strncmp -> is it safe ?
static int	cmp_ignore_case(const char *s1, const char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s2[i] && ft_tolower(s1[i]) == ft_tolower(s2[i]))
		i++;
	return((unsigned char)ft_tolower(s1[i]) - (unsigned char)ft_tolower(s2[i]));
}

// Bubble sort
static void	sort_matches(char **matches, int count)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (cmp_ignore_case(matches[j], matches[j + 1]) > 0)
			{
				tmp = matches[j];
				matches[j] = matches[j + 1];
				matches[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

char	**get_wildcard_matches(char *pattern)
{
	int		count;
	char	**matches;

	count = count_matches(pattern);
	if (count == 0)
	{
		matches = malloc(sizeof(char *) * 2);
		if (!matches)
			return (NULL);
		matches[0] = ft_strdup(pattern);
		matches[1] = NULL;
		return (matches);
	}
	matches = malloc(sizeof(char *) * (count + 1));
	if (!matches)
		return (NULL);
	matches = fill_matches(pattern, matches, count);
	if (matches)
		sort_matches(matches, count);
	return (matches);
}
