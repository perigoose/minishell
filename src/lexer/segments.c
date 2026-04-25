/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   segments.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/07 14:27:14 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 18:04:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_segment	*new_segment(char *str, t_quote_type quote_type)
{
	t_segment	*segment;

	segment = malloc(sizeof(t_segment));
	if (!segment)
		return (NULL);
	segment->str = ft_strdup(str);
	if (!segment->str)
		return (free(segment), NULL);
	segment->quote_type = quote_type;
	segment->next = NULL;
	return (segment);
}

void	add_segment_back(t_segment **segments, t_segment *new)
{
	t_segment	*last;

	if (!*segments)
	{
		*segments = new;
		return ;
	}
	last = *segments;
	while (last->next)
		last = last->next;
	last->next = new;
}

char	*join_segments(t_segment *segments)
{
	char	*res;

	if (!segments)
		return (ft_strdup(""));
	res = ft_strdup(segments->str);
	segments = segments->next;
	while (segments)
	{
		res = ft_strjoinfree(res, segments->str, S1);
		segments = segments->next;
	}
	return (res);
}
