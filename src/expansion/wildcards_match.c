/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_match.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 16:18:01 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 17:05:03 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	match_pattern(char *pattern, char *str)
{
	char	*p_back;
	char	*s_back;

	p_back = NULL;
	s_back = NULL;
	while (*str)
	{
		if (*pattern == *str)
		{
			pattern++;
			str++;
		}
		else if (*pattern == '*')
		{
			p_back = pattern++;
			s_back = str;
		}
		else if (p_back)
		{
			pattern = p_back + 1;
			str = ++s_back;
		}
		else
			return (0);
	}
	while (*pattern == '*')
		pattern++;
	return (*pattern == '\0');

}
