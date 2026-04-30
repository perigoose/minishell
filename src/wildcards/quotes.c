/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:22:36 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/30 13:00:12 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// In-band signaling: replace '*' inside quoted segments with \x01 sentinel
void	encode_quoted_stars(t_segment *segment)
{
	int	i;

	while (segment)
	{
		if (segment->quote_type != UNQUOTED)
		{
			i = 0;
			while (segment->str[i])
			{
				if (segment->str[i] == '*')
					segment->str[i] = '\x01';
				i++;
			}
		}
		segment = segment->next;
	}
}

// Restore '*' from \x01 sentinels after wildcard matching is done
void	decode_stars(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		if (str[i] == '\x01')
			str[i] = '*';
		i++;
	}
}
