#include "minishell.h"

// single-quoted => xstrdup; else => expand variables
static char	*expand_one_segment(t_segment *seg, t_sh *sh)
{
	if (seg->quote_type == SINGLE_QUOTED)
		return (xstrdup(seg->str));
	return (expander(seg->str, sh));
}

// Concat all segments of an argv entry (expanding each based on quote_type)
static char	*expand_segments(t_segment *segs, t_sh *sh)
{
	char	*res;

	res = xstrdup("");
	while (segs)
	{
		res = xstrjoinfree(res, expand_one_segment(segs, sh), BOTH);
		segs = segs->next;
	}
	return (res);
}

// Removes argv[i] (= shift argv & seg_array left by 1 starting at index i)
static void	remove_argv_at(t_cmd *cmd, int i)
{
	free_segments(cmd->seg_array[i]);
	while (cmd->argv[i + 1])
	{
		cmd->argv[i] = cmd->argv[i + 1];
		cmd->seg_array[i] = cmd->seg_array[i + 1];
		i++;
	}
	cmd->argv[i] = NULL;
	cmd->seg_array[i] = NULL;
}

// Expand argv entry, remove if empty and unquoted
static void	expand_argv_at(t_cmd *cmd, int *i, t_sh *sh)
{
	char	*expanded;

	expanded = expand_segments(cmd->seg_array[*i], sh);
	free(cmd->argv[*i]);
	if (!*expanded && !was_quoted(cmd, *i))
	{
		free(expanded);
		remove_argv_at(cmd, *i);
		return ;
	}
	cmd->argv[*i] = expanded;
	(*i)++;
}

// 1. Encode quoted stars, 2. expand argv entries, 3. expand wildcards
void	expand_argv(t_cmd *cmd, t_sh *sh)
{
	int	i;

	if (!cmd || !cmd->argv)
		return ;
	i = 0;
	while (cmd->seg_array && cmd->seg_array[i])
		encode_quoted_stars(cmd->seg_array[i++]);
	i = 0;
	while (cmd->argv[i])
		expand_argv_at(cmd, &i, sh);
	expand_wildcards_in_cmd(cmd);
}
