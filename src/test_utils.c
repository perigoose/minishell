/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 10:01:58 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:22:09 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

const char	*get_token_name(int type)
{
	static const char	*name[] = {
	[WORD] = "WORD",
	[PIPE] = "|",
	[AND] = "&&",
	[OR] = "||",
	[LEFT_PAREN] = "(",
	[RIGHT_PAREN] = ")",
	[REDIR_IN] = "<",
	[REDIR_OUT] = ">",
	[HEREDOC] = "<<",
	[APPEND] = ">>",
	[INVALID] = "INVALID"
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
	if (!tokens)
		ft_putendl_fd("No tokens!", 1);
	while (tokens)
	{
		// this test is invalid now I think
		if (tokens->content && !is_redir_token(tokens->type))
			ft_printf("\033[31m%s\033[0m\n", tokens->content);
		else if (tokens->content && is_redir_token(tokens->type))
			ft_printf("%s\033[1;33m%s\033[0m\n", tokens->content, get_token_name(tokens->type));
		else
			ft_printf("\033[1;33m%s\033[0m\n", get_token_name(tokens->type));
		tokens = tokens->next;
	}
}
