/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:59 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 14:50:59 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*new_env_var(char *key, char *value, int is_exported)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = key;
	node->value = value;
	node->is_exported = is_exported;
	node->next = NULL;
	return (node);
}

// idem qu'au dessus
void	add_env_var_back(t_env **env, t_env *new)
{
	t_env	*last;

	if (!*env)
	{
		*env = new;
		return ;
	}
	last = *env;
	while (last->next)
		last = last->next;
	last->next = new;
}

t_env	*init_env(char **envp)
{
	t_env	*env;
	t_env	*new;
	char	*key;
	char	*value;
	char	*equal;

	env = NULL;
	while (*envp)
	{
		equal = ft_strchr(*envp, '=');
		key = ft_substr(*envp, 0, equal - *envp);
		value = ft_strdup(equal + 1);
		new = new_env_var(key, value, 1);
		add_env_var_back(&env, new);
		envp++;
	}
	return (env);
}

// TODO: error handling (and further split if needed)
void	set_env_var(t_env **env, char *key, char *value, int is_exported)
{
	t_env	*var;
	t_env	*new;

	var = get_env_var(*env, key);
	if (var)
	{
		free(var->value);
		var->value = ft_strdup(value);
		var->is_exported |= is_exported;
		return ;
	}
	new = new_env_var(ft_strdup(key), ft_strdup(value), is_exported);
	add_env_var_back(env, new);
}
