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
	segment->str = str;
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

// TODO: if !segments won't happen (depends on error handling upstream),
// 		 let's re-simplify the function
char	*join_segments(t_segment *segments)
{
	char	*result;
	char	*tmp;

	if (!segments)
		return (ft_strdup(""));
	result = ft_strdup(segments->str);
	segments = segments->next;
	while (segments)
	{
		tmp = ft_strjoin(result, segments->str);
		free(result);
		result = tmp;
		segments = segments->next;
	}
	return (result);
}
