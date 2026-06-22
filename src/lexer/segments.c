#include "minishell.h"

t_segment	*new_segment(char *str, t_quote_type quote_type)
{
	t_segment	*segment;

	segment = xcalloc(1, sizeof(t_segment));
	segment->str = xstrdup(str);
	segment->quote_type = quote_type;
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
		return (xstrdup(""));
	res = xstrdup(segments->str);
	segments = segments->next;
	while (segments)
	{
		res = xstrjoinfree(res, segments->str, S1);
		segments = segments->next;
	}
	return (res);
}
