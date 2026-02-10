/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 09:24:10 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/10 19:13:55 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_tokens(t_token *tokens)
{
	const char	*g_token_names[] = {
		"WORD",
		"SINGLE_QUOTED",
		"DOUBLE_QUOTED",
		"PIPE",
		"AND",
		"OR",
		"LEFT_PAREN",
		"RIGHT_PAREN",
		"REDIR_IN",
		"REDIR_OUT",
		"HEREDOC",
		"APPEND"
	};

	while (tokens)
	{
		printf("%s: %s\n", g_token_names[tokens->type], tokens->content);
		tokens = tokens->next;
	}
}

t_node	*new_node(t_node_type type)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->type = type;
	node->left = NULL;
	node->right = NULL;
	node->cmd = NULL;
	if (type == NODE_CMD)
	{
		node->cmd = malloc(sizeof(t_cmd));
		if (!node->cmd)
		{
			free(node);
			return (NULL);
		}
		node->cmd->argv = NULL;
		node->cmd->redirs = NULL;
	}
	return (node);
}

// void	free_array(char **array)
// {
// 	char **tmp_array;
//
// 	if (!array)
// 		return ;
// 	tmp_array = array;
// 	while (*array)
// 	{
// 		free(*array);
// 		array++;
// 	}
// 	free(tmp_array);
// }
