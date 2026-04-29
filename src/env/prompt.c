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

static char	*get_display_path(t_sh *sh)
{
	char	cwd[PATH_MAX];
	char	*home;
	int		home_len;

	if (!getcwd(cwd, sizeof(cwd)))
		ft_strlcpy(cwd, ".", sizeof(cwd));
	home = get_env_var_value(sh->env, "HOME");
	if (!home)
		return (ft_strdup(cwd));
	home_len = ft_strlen(home);
	if (!ft_strncmp(cwd, home, home_len)
		&& (cwd[home_len] == '/' || cwd[home_len] == '\0'))
		return (ft_strjoin("~", cwd + home_len));
	return (ft_strdup(cwd));
}

static char	*build_user(t_sh *sh)
{
	char	*user;
	char	*res;

	user = get_env_var_value(sh->env, "USER");
	if (!user)
		user = "user";
	res = ft_strjoin("\001\033[1;30;41m\002", user);
	if (!res)
		return (NULL);
	return (ft_strjoinfree(res, "@minishell\001\033[22;33;49m\002 ", S1));
}

char	*build_prompt(t_sh *sh)
{
	char	*prompt;
	char	*st;

	prompt = build_user(sh);
	prompt = ft_strjoinfree(prompt, get_display_path(sh), BOTH);
	if (sh->exit_status)
	{
		// TODO: itoa not protected ?
		st = ft_strjoinfree("\001\033[31m\002 ", ft_itoa(sh->exit_status), S2);
		prompt = ft_strjoinfree(prompt, st, BOTH);
	}
	return (ft_strjoinfree(prompt, "\001\033[m\002 $ ", S1));
}
