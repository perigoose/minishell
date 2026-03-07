/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_segments.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/07 14:27:14 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/07 14:27:14 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_word_segment	*new_word_segment(char *str, t_quote_type quote_type)
{
	t_word_segment	*segment;

	segment = malloc(sizeof(t_word_segment));
	if (!segment)
		return (NULL);
	segment->str = str;
	segment->quote_type = quote_type;
	segment->next = NULL;
	return (segment);
}

void	add_word_segment_back(t_word_segment **segments, t_word_segment *new)
{
	t_word_segment *last;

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

char	*join_word_segments(t_word_segment *segments)
{
	char	*result;
	char	*tmp;

	result = ft_strdup("");
	while (segments)
	{
		tmp = ft_strjoin(result, segments->str);
		free(result);
		result = tmp;
		segments = segments->next;
	}
	return (result);
}

void	free_word_segments(t_word_segment *segments)
{
	t_word_segment	*tmp;

	while (segments)
	{
		tmp = segments->next;
		free(segments->str);
		free(segments);
		segments = tmp;
	}
}
