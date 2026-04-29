/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/09 12:21:44 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/09 12:21:44 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: Pas fan de ma separation des fichiers free
// Mettre le free dans l'endroit ou je cree ?
// ou mieux redecouper ici?

void	free_array(char **array)
{
	char	**tmp;

	if (!array)
		return ;
	tmp = array;
	while (*array)
		free(*array++);
	free(tmp);
}

void	free_env(t_env *env)
{
	t_env	*tmp;

	while (env)
	{
		tmp = env->next;
		free(env->key);
		free(env->value);
		free(env);
		env = tmp;
	}
}

void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens->next;
		free(tokens->content);
		free_segments(tokens->segments);
		free(tokens);
		tokens = tmp;
	}
}

void	free_ast(t_node *node)
{
	if (!node)
		return ;
	free_ast(node->left);
	free_ast(node->right);
	if (node->cmd)
		free_cmd(node->cmd);
	free(node);
}

void	free_sh(t_sh *sh)
{
	if (!sh)
		return ;
	free_env(sh->env);
	free_ast(sh->ast);
	free(sh->prompt);
}
