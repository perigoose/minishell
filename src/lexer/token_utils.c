/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/17 19:44:13 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 19:44:13 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
