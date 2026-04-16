#include "minishell.h"

int	was_quoted(t_cmd *cmd, int i)
{
	t_segment	*seg;

	if (!cmd->segment_array || !cmd->segment_array[i])
		return (0);
	seg = cmd->segment_array[i];
	while (seg)
	{
		if (seg->quote_type != UNQUOTED)
			return (1);
		seg = seg->next;
	}
	return (0);
}
