/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   match.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:18:01 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:10:30 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	cmp_filenames(const char *s1, const char *s2)
{
	while (*s1 && *s2)
	{
		if (WILDCARD_CASE_SENSITIVE)
		{
			if (*s1 != *s2)
				break ;
		}
		else
		{
			if (ft_tolower(*s1) != ft_tolower(*s2))
				break ;
		}
		s1++;
		s2++;
	}
	if (WILDCARD_CASE_SENSITIVE)
		return ((unsigned char)*s1 - (unsigned char) *s2);
	return ((unsigned char)ft_tolower(*s1) - (unsigned char)ft_tolower(*s2));
}

// Bubble sort matches array in-place
void	sort_matches(char **matches, int cnt)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (i < cnt - 1)
	{
		j = 0;
		while (j < cnt - i - 1)
		{
			if (cmp_filenames(matches[j], matches[j + 1]) > 0)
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

// 1 step of glob backtracking: handles char match, wildcard match, or retry
static int	step_pattern(char **p_pos, char **s_pos, char **p_sta, char **s_sta)
{
	if (**p_pos == **s_pos)
	{
		(*p_pos)++;
		(*s_pos)++;
		return (1);
	}
	if (**p_pos == '*')
	{
		*p_sta = (*p_pos)++;
		*s_sta = *s_pos;
		return (1);
	}
	else if (*p_sta)
	{
		*p_pos = *p_sta + 1;
		*s_pos = ++(*s_sta);
		return (1);
	}
	return (0);
}

// Glob match with backtracking: '*' matches any substring, returns 1/0
int	match_pattern(char *pattern, char *str)
{
	char	*p_back;
	char	*s_back;

	p_back = NULL;
	s_back = NULL;
	while (*str)
		if (!step_pattern(&pattern, &str, &p_back, &s_back))
			return (0);
	while (*pattern == '*')
		pattern++;
	return (*pattern == '\0');
}
