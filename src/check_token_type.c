/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_token_type.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 16:26:52 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/10 16:30:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_control_operator(int type)
{
	return (type == PIPE
		|| type == AND
		|| type == OR
		|| type == RIGHT_PAREN);
}

int	is_redirection(int type)
{
	return (type == REDIR_IN
		|| type == REDIR_OUT
		|| type == HEREDOC
		|| type == APPEND);
}

int	is_word_or_quoted(int type)
{
	return (type == WORD
		|| type == SINGLE_QUOTED
		|| type == DOUBLE_QUOTED);
}

int	is_parenthesis(int type)
{
	return (type == LEFT_PAREN
		|| type == RIGHT_PAREN);
}
