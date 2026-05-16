/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 10:02:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:05:20 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
