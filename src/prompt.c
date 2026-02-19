/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/18 19:31:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	set_prompt(t_shell *ctx)
{
	char	*user;

	user = get_env_variable("USER", ctx->env);
	if (!user)
		user = "user";
	ctx->prompt = ft_strjoin(user, "\033[33m@\033[31mminishell\033[0m $ ");
	// TODO if malloc error: free everything and exit
}
