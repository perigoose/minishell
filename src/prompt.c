/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 15:15:51 by lrussier         ###   ########.fr       */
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

void	set_prompt(t_shell *ctx)
{
	char	*user;

	user = get_env_variable("USER", ctx->env);
	if (!user)
		user = "user";
	ctx->prompt = ft_strjoin(user, "@minishell $ ");
	// TODO if malloc error: free everything and exit
}
