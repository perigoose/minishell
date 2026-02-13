/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 09:24:10 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/13 16:55:28 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

// TODO: add to libft ?
char	*ft_char_to_str(char c)
{
	char	*str;

	str = malloc(2);
	if (!str)
		return (NULL);
	str[0] = c;
	str[1] = '\0';
	return (str);
}

// TODO: complete with real error handling
void	stub_error()
{
	return ;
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
