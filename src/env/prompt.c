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

static char	*get_display_path(t_shell *shell)
{
	char	cwd[PATH_MAX];
	char	*home;
	int		home_len;

	if (!getcwd(cwd, sizeof(cwd)))
		ft_strlcpy(cwd, ".", sizeof(cwd));
	home = get_env_var_value(shell->env, "HOME");
	if (!home)
		return (ft_strdup(cwd));
	home_len = ft_strlen(home);
	if (!ft_strncmp(cwd, home, home_len)
		&& (cwd[home_len] == '/' || cwd[home_len] == '\0'))
		return (ft_strjoin("~", cwd + home_len));
	return (ft_strdup(cwd));
}

void	build_prompt(t_shell *shell)
{
	char	*user;
	char	*cwd;
	char	*prompt;

	user = get_env_var_value(shell->env, "USER");
	if (!user)
		user = "user";
	cwd = get_display_path(shell);
	prompt = ft_strjoin("\001\e[1;30;41m\002", user);
	prompt = ft_strjoinfree(prompt, "@minishell\001\e[22;33;49m\002 ", S1);
	prompt = ft_strjoinfree(prompt, cwd, BOTH);
	if (shell->exit_status)
	{
		prompt = ft_strjoinfree(prompt, "\001\e[31m\002 ", S1);
		prompt = ft_strjoinfree(prompt, ft_itoa(shell->exit_status), BOTH);
	}
	prompt = ft_strjoinfree(prompt, "\001\e[m\002 $ ", S1);
	shell->prompt = prompt;
}
