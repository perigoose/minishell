#include "minishell.h"

int	is_quoted(t_segment *segments)
{
	while (segments)
	{
		if (segments->quote_type != UNQUOTED)
			return (1);
		segments = segments->next;
	}
	return (0);
}

int	was_quoted(t_cmd *cmd, int i)
{
	if (!cmd->seg_array || !cmd->seg_array[i])
		return (0);
	return (is_quoted(cmd->seg_array[i]));
}
