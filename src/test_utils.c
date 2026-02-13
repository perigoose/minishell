/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 10:01:58 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/13 13:57:28 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

const char	*get_token_name(int type)
{
	static const char	*name[] = {
	[WORD] = "WORD",
	[SINGLE_QUOTED] = "SINGLE_QUOTED",
	[DOUBLE_QUOTED] = "DOUBLE_QUOTED",
	[PIPE] = "PIPE",
	[AND] = "AND",
	[OR] = "OR",
	[LEFT_PAREN] = "LEFT_PAREN",
	[RIGHT_PAREN] = "RIGHT_PAREN",
	[REDIR_IN] = "<",
	[REDIR_OUT] = ">",
	[HEREDOC] = "<<",
	[APPEND] = ">>"
	};

	return (name[type]);
}

const char	*get_node_name(int type)
{
	static const char	*name[] = {
	[NODE_CMD] = "CMD",
	[NODE_PIPE] = " | ",
	[NODE_AND] = " || ",
	[NODE_OR] = " && "
	};

	return (name[type]);
}
void	print_tokens(t_token *tokens)
{

	while (tokens)
	{
		if (tokens->content)
			printf("\033[31m%s:\033[0m %s\n", get_token_name(tokens->type), tokens->content);
		else
			printf("\033[1;33m%s\033[0m\n", get_token_name(tokens->type));
		tokens = tokens->next;
	}
}

