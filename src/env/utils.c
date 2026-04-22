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

// for export
int	count_exported_env_var(t_env *env)
{
	int	count;

	count = 0;
	while(env)
	{
		if (env->is_exported)
			count++;
		env = env->next;
	}
	return (count);
}

// for exec (merge with above?)
int	count_exported_non_null_env_var(t_env *env)
{
	int	count;

	count = 0;
	while (env)
	{
		if (env->value && env->is_exported)
			count++;
		env = env->next;
	}
	return (count);
}

// This function is used to convert the linked list to an array,
// in order to be able to use it in execve for child commands,
// i.e to have environment variables available for child commands
// Does not inclue variables with NULL value
char	**env_list_to_array(t_env *env)
{
	char	**envp;
	char	*joined_var;
	int		i;

	envp = malloc(sizeof(char *) * (count_exported_non_null_env_var(env) + 1));
	if (!envp)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->value && env->is_exported)
		{
			joined_var = ft_strjoin(env->key, "=");
			envp[i++] = ft_strjoin(joined_var, env->value);
			free(joined_var);
		}
		env = env->next;
	}
	envp[i] = NULL;
	return (envp);
}
