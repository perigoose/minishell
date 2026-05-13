/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dir.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:10:20 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:10:20 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: difference entre base et name

// opendir(".") if dir is empty, else opendir(dir)
static DIR	*open_pattern_dir(char *dir)
{
	if (!*dir)
		return (opendir("."));
	return (opendir(dir));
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

// Concatenate dir + name, or just strdup name if dir is empty
static char	*build_match(char *dir, char *name)
{
	if (!*dir)
		return (ft_strdup(name));
	return (ft_strjoin(dir, name));
}

// First pass: cnt entries matching base in dir_path
int	cnt_matches(char *dir, char *base)
{
	DIR				*d;
	struct dirent	*entry;
	int				cnt;

	cnt = 0;
	d = open_pattern_dir(dir);
	if (!d)
		return (0);
	cnt = 0;
	entry = readdir(d);
	while (entry)
	{
		if (is_match(base, entry->d_name))
			cnt++;
		entry = readdir(d);
	}
	closedir(d);
	return (cnt);
}

// Second pass: fill pre-allocated matches array with matched names
int	fill_matches(char *dir, char *base, char **matches, int cnt)
{
	DIR				*d;
	struct dirent	*entry;
	int				i;

	d = open_pattern_dir(dir);
	if (!d)
		return (0);
	i = 0;
	entry = readdir(d);
	while (entry && i < cnt)
	{
		if (is_match(base, entry->d_name))
		{
			matches[i] = build_match(dir, entry->d_name);
			if (!matches[i])
				return (closedir(d), 0);
			i++;
		}
		entry = readdir(d);
	}
	closedir(d);
	return (1);
}
