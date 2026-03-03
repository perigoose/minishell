/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:50:19 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// OPTIONAL: Replace "minishell" by hostname
void	set_prompt(t_shell *shell)
{
	char	*user;

	user = get_env_variable_value("USER", shell->env);
	if (!user)
		user = "user";
	shell->prompt = ft_strjoin("\033[1;30;41m", user);
	shell->prompt = ft_strjoin(shell->prompt, "@minishell\033[m $ ");
}
