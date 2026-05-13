/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 09:47:20 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/13 10:36:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

int	cnt_exported_env_var(t_env *env, int include_null_values)
{
	int	cnt;

	cnt = 0;
	while (env)
	{
		if (env->is_exported && (env->value || include_null_values))
			cnt++;
		env = env->next;
	}
	return (cnt);
}
