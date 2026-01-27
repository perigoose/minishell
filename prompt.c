/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 12:53:13 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char *get_env_variable(char *var, t_env *env)
{
	int var_len;

	var_len = ft_strlen(var);
	while (env && ft_strncmp(var, env->key, var_len + 1))
		env = env->next;
	if (!env)
		return (NULL);
	return (env->value);
}

char *set_prompt(t_env *env)
{
	char	*user;
	char	*prompt;

	user = get_env_variable("USER", env);
	if (!user)
		user = "user";
	prompt = ft_strjoin(user, "@minishell $ ");
	// if malloc error: free everything and exit
	return (prompt);
}

