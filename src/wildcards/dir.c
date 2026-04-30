/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dir.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evaristegalois <lrussier@student.42belgiu  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/30 12:59:58 by evaristegaloi     #+#    #+#             */
/*   Updated: 2026/04/30 13:00:07 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// opendir(".") if dir_path is empty, else opendir(dir_path)
static DIR	*open_pattern_dir(char *dir_path)
{
	if (!*dir_path)
		return (opendir("."));
	return (opendir(dir_path));
}

// True if entry is not '.'/'..' and matches base, respecting hidden-file rule
static int	is_match(char *base, char *name)
{
	if (!ft_strcmp(name, ".") || !ft_strcmp(name, ".."))
		return (0);
	if (name[0] == '.' && base[0] != '.')
		return (0);
	return (match_pattern(base, name));
}

// Concatenate dir_path + name, or just strdup name if dir_path is empty
static char	*build_match(char *dir_path, char *name)
{
	if (!*dir_path)
		return (ft_strdup(name));
	return (ft_strjoin(dir_path, name));
}

// First pass: count entries matching base in dir_path
int	count_matches(char *dir_path, char *base)
{
	DIR				*dir;
	struct dirent	*entry;
	int				count;

	count = 0;
	dir = open_pattern_dir(dir_path);
	if (!dir)
		return (0);
	count = 0;
	entry = readdir(dir);
	while (entry)
	{
		if (is_match(base, entry->d_name))
			count++;
		entry = readdir(dir);
	}
	closedir(dir);
	return (count);
}

// Second pass: fill pre-allocated matches array with matched names
int	fill_matches(char *dir_path, char *base, char **matches, int count)
{
	DIR				*dir;
	struct dirent	*entry;
	int				i;

	dir = open_pattern_dir(dir_path);
	if (!dir)
		return (0);
	i = 0;
	entry = readdir(dir);
	while (entry && i < count)
	{
		if (is_match(base, entry->d_name))
		{
			matches[i] = build_match(dir_path, entry->d_name);
			if (!matches[i])
				return (closedir(dir), 0);
			i++;
		}
		entry = readdir(dir);
	}
	closedir(dir);
	return (1);
}
