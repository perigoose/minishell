/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 10:32:04 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: nice-to-have, replace "minishell" by hostname
void	set_prompt(t_shell *ctx)
{
	char	*user;

	user = get_env_variable("USER", ctx->env);
	if (!user)
		user = "user";
	// TODO: Handle malloc errors
	ctx->prompt = ft_strjoin("\033[1;30;41m", user);
	ctx->prompt = ft_strjoin(ctx->prompt, "\033[33m@\033[30mminishell\033[0m $ ");
}
