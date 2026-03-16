/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 14:39:00 by sthirry           #+#    #+#             */
/*   Updated: 2026/02/23 14:52:02 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_new(char *key, char *value, int is_exported)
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

void	env_add_back(t_env **env, t_env *new)
{
	t_env	*tmp;

	if (!*env)
	{
		*env = new;
		return ;
	}
	tmp = *env;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

// TODO: protect malloc errors
t_env	*env_init(char **envp)
{
	t_env	*env;
	char	*key;
	char	*value;
	char	*equal;

	env = NULL;
	while (*envp)
	{
		equal = ft_strchr(*envp, '=');
		key = ft_substr(*envp, 0, equal - *envp);
		value = ft_strdup(equal + 1);
		env_add_back(&env, env_new(key, value, 1));
		envp++;
	}
	return (env);
}

void	env_clear(t_env *env)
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

// TODO: last line is a bit uggly
// TODO: error management ?
void	env_set(t_env **env, char *key, char *value, int is_exported)
{
	t_env	*var;

	var = get_env_variable(key, *env);
	if (var)
	{
		free(var->value);
		var->value = ft_strdup(value);
		var->is_exported |= is_exported;
		return ;
	}
	env_add_back(env, env_new(ft_strdup(key), ft_strdup(value), is_exported));
}
