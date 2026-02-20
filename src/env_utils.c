/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 19:06:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/20 13:12:45 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**env_list_to_array(t_env *env)
{
	t_env	*tmp;
	char	**envp;
	int		i;
	char 	*joined;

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
		if (tmp->value)
		{
			joined = ft_strjoin(tmp->key, "=");
			// TODO: handle error
			envp[i] = ft_strjoin(joined, tmp->value);
			// TODO: handle error
			free(joined);
		}
		else
			// TODO: checker si ca c'est bon car ca me parait bizarre:
            // Si pas de valeur, on met juste la clé (ou on ignore, selon les shells)
            // Pour bash simple: export A -> A est dans l'env mais sans =
			envp[i] = ft_strdup(tmp->key);
		i++;
		tmp = tmp->next;
	}
	envp[i] = NULL;
	return(envp);
}

char	*get_env_variable(char *var, t_env *env)
{
	int	var_len;

	var_len = ft_strlen(var);
	while (env && ft_strncmp(var, env->key, var_len + 1))
		env = env->next;
	if (!env)
		return (NULL);
	return (env->value);
}

