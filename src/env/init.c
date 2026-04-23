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

// This function duplicated the `key` and `value` strings (DEEP COPY)
static t_env	*new_env_var(char *key, char *value, int is_exported)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	if (!node->key)
		return (free(node), NULL);
	node->value = NULL;
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
			return (free(node->key), free(node), NULL);
	}
	node->is_exported = is_exported;
	node->next = NULL;
	return (node);
}

static void	add_env_var_back(t_env **env, t_env *new)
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

// Sets an env variable from its `key` and `value`
int	set_env_var(t_env **env, char *key, char *value, int is_exported)
{
	t_env	*var;
	t_env	*new;
	char	*dup;

	var = get_env_var(*env, key);
	if (var)
	{
		if (value)
		{
			dup = ft_strdup(value);
			if (!dup)
				return (0);
			free(var->value);
			var->value = dup;
		}
		var->is_exported |= is_exported;
		return (1);
	}
	new = new_env_var(key, value, is_exported);
	if (!new)
		return (0);
	add_env_var_back(env, new);
	return (1);
}

// Sets an env variable from the "key=value" string (`=` must be present)
int	parse_and_set_env_var(t_env **env, char *var, int is_exported)
{
	char	*equal;
	char	*key;
	int		ret;

	equal = ft_strchr(var, '=');
	if (!equal)
		return (set_env_var(env, var, NULL, is_exported));
	key = ft_substr(var, 0, equal - var);
	if (!key)
		return (0);
	ret = set_env_var(env, key, equal + 1, is_exported);
	free(key);
	return (ret);
}

t_env	*init_env(char **envp)
{
	t_env	*env;

	env = NULL;
	while (*envp)
	{
		if (!parse_and_set_env_var(&env, *envp, 1))
			return (free_env(env), NULL);
		envp++;
	}
	return (env);
}
