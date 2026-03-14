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

// SEB (un peu redondante avec la suivante)
t_env	*get_env_variable(char *var, t_env *env)
{
	int	var_len;

	var_len = ft_strlen(var);
	while (env)
	{
		if (!ft_strncmp(var, env->key, var_len))
			return (env);
		env = env->next;
	}
	return (NULL);
}

char	*get_env_variable_value(char *var, t_env *env)
{
	int	var_len;

	var_len = ft_strlen(var);
	while (env)
	{
		if (!ft_strncmp(var, env->key, var_len + 1))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

// pourquoi on passe pasr un tmp ?
char	**env_list_to_array(t_env *env)
{
	t_env	*tmp;
	char	**envp;
	int		i;
	char	*joined;

	i = 0;
	tmp = env;
	while (tmp)
	{
		i++;
		tmp = tmp->next;
	}
	envp = malloc(sizeof(char *) * (i + 1));
	if (!envp)
		return (NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		// CHECK: Variables without tmp->value?
		if (tmp->value && env->is_exported)
		{
			joined = ft_strjoin(tmp->key, "=");
			envp[i] = ft_strjoin(joined, tmp->value);
			free(joined);
		}
		i++;
		tmp = tmp->next;
	}
	envp[i] = NULL;
	return (envp);
}

void	env_remove(t_env **env, char *var)
{
	t_env	*cur;
	t_env	*prev;
	int		var_len;

	var_len = ft_strlen(var);
	cur = *env;
	prev = NULL;
	while (cur)
	{
		if (ft_strncmp(cur->key, var, var_len) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				*env = cur->next;
			free(cur->key);
			free(cur->value);
			free(cur);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}
