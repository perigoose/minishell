#include "minishell.h"

static int	cnt_argv(char **argv)
{
	int	len;

	len = 0;
	while (argv && argv[len])
		len++;
	return (len);
}

static t_segment	*dup_segments(t_segment *src)
{
	t_segment	*head;

	head = NULL;
	while (src)
	{
		add_segment_back(&head, new_segment(src->str, src->quote_type));
		src = src->next;
	}
	return (head);
}

static void	grow_cmd_argv(t_cmd *cmd, int len, t_token *token)
{
	char		**new_argv;
	t_segment	**new_segs;

	new_argv = xmalloc((len + 2) * sizeof(char *));
	new_segs = xmalloc((len + 2) * sizeof(t_segment *));
	ft_memcpy(new_argv, cmd->argv, len * sizeof(char *));
	ft_memcpy(new_segs, cmd->seg_array, len * sizeof(t_segment *));
	new_argv[len] = xstrdup(token->content);
	new_segs[len] = dup_segments(token->segments);
	new_argv[len + 1] = NULL;
	new_segs[len + 1] = NULL;
	free(cmd->argv);
	free(cmd->seg_array);
	cmd->argv = new_argv;
	cmd->seg_array = new_segs;
}

void	add_word_to_cmd(t_cmd *cmd, t_token **token)
{
	int	len;

	len = cnt_argv(cmd->argv);
	grow_cmd_argv(cmd, len, *token);
	*token = (*token)->next;
}
