/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 11:54:16 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 13:43:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	set_shlvl(t_sh *sh)
{
	char	*str;
	int		lvl;
	int		ret;

	str = get_env_var_value(sh->env, "SHLVL");
	if (!str)
		lvl = 1;
	else
		lvl = ft_atoi(str) + 1;
	str = ft_itoa(lvl);
	if (!str)
		return (0);
	ret = set_env_var(&sh->env, "SHLVL", str, 1);
	free(str);
	return (ret);
}

int	init_shell(t_sh *sh, char **envp)
{
	ft_bzero(sh, sizeof(t_sh));
	sh->env = init_env(envp);
	if (!sh->env)
		return (0);
	if (!set_shlvl(sh))
		return (0);
	if (!set_env_var(&sh->env, "0", "mish", 0))
		return (0);
	sh->is_running = 1;
	sh->is_interactive = isatty(STDIN_FILENO);
	sh->saved_stdin = -1;
	return (1);
}
