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

static int	find_equal(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=')
		i++;
	return (i);
}

static t_env	*env_new(char *key, char *value, int is_exported)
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

static void	env_add_back(t_env **env, t_env *new)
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

t_env	*env_init(char **envp)
{
	t_env	*env;
	char	*key;
	char	*value;
	int		i;

	env = NULL;
	while (*envp)
	{
		i = find_equal(*envp);
		key = ft_substr(*envp, 0, i);
		value = ft_strdup(*envp + i + 1);
		env_add_back(&env, env_new(key, value, 1));
		envp++;
	}
	return (env);
}

// SEB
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

// SEB
void	env_set(t_env **env, char *key, char *value, int is_exported)
{
	t_env	*node;

	node = get_env_variable(key, *env);
	if (node)
	{
		free(node->value);
		node->value = ft_strdup(value);
		node->is_exported = is_exported;
		return ;
	}
	env_add_back(env, env_new(ft_strdup(key), ft_strdup(value), is_exported));
}
