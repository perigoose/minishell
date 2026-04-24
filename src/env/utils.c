/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 19:06:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:36:26 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: reorg fonctions dans env / env utils
// meme celles de env init

t_env	*get_env_var(t_env *env, char *key)
{
	while (env)
	{
		if (!ft_strcmp(key, env->key))
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_var_value(t_env *env, char *key)
{
	t_env	*var;

	var = get_env_var(env, key);
	if (!var)
		return (NULL);
	return (var->value);
}

void	remove_env_var(t_env **env, char *key)
{
	t_env	*to_free;

	while (*env)
	{
		if (!ft_strcmp(key, (*env)->key))
		{
			to_free = *env;
			*env = (*env)->next;
			free(to_free->key);
			free(to_free->value);
			free(to_free);
			return ;
		}
		env = &(*env)->next;
	}
}

int	count_exported_env_var(t_env *env, int include_null_values)
{
	int	count;

	count = 0;
	while (env)
	{
		if (env->is_exported && (env->value || include_null_values))
			count++;
		env = env->next;
	}
	return (count);
}

static int	build_envp_entry(char **envp, int i, t_env *env)
{
	char	*joined;

	joined = ft_strjoin(env->key, "=");
	if (!joined)
		return (0);
	envp[i] = ft_strjoin(joined, env->value);
	free(joined);
	if (!envp[i])
		return (0);
	return (1);
}

// Only exported variables with non-null values
char	**env_list_to_array(t_env *env)
{
	char	**envp;
	int		i;

	envp = ft_calloc(count_exported_env_var(env, 0) + 1, sizeof(char *));
	if (!envp)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->value && env->is_exported)
		{
			if (!build_envp_entry(envp, i, env))
				return (free_array(envp), NULL);
			i++;
		}
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}
