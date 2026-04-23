#include "minishell.h"

int	is_ctrl_op(int type)
{
	return (type == PIPE
		|| type == AND
		|| type == OR);
}

// TODO: maybe remove this one?
int	is_ctrl_op_or_rparen(int type)
{
	return (is_ctrl_op(type) || type == RIGHT_PAREN);
}

int	is_redir(int type)
{
	return (type == REDIR_IN
		|| type == REDIR_OUT
		|| type == HEREDOC
		|| type == APPEND);
}
