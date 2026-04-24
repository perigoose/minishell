/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 15:05:12 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/17 15:08:19 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int set_shlvl(t_sh *sh)
{
	char	*shlvl_str;
	int 	shlvl_int;
	int		ret;

	shlvl_str = get_env_var_value(sh->env, "SHLVL");
	if (!shlvl_str)
		shlvl_int = 1;
	else
		shlvl_int = ft_atoi(shlvl_str) + 1;
	shlvl_str = ft_itoa(shlvl_int);
	if (!shlvl_str)
		return (0);
	ret = set_env_var(&sh->env, "SHLVL", shlvl_str, 1);
	free(shlvl_str);
	return (ret);
}

int	init_minishell(t_sh *sh, char **envp)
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
	sh->exit_status = 0;
	sh->line_number = 0;
	sh->is_interactive = isatty(STDIN_FILENO);
	return (1);
}

char	*read_line_interactive(t_sh *sh)
{
	char	*line;

	build_prompt(sh);
	line = readline(sh->prompt);
	free(sh->prompt);
	sh->prompt = NULL;
	return (line);
}

char	*read_line_non_interactive(void)
{
	char	*line;
	int		len;

	line = get_next_line(STDIN_FILENO);
	if (!line)
		return (NULL);
	len = ft_strlen(line);
	if (line[len - 1] == '\n')
		line[len - 1] = '\0';
	return (line);
}

void	update_exit_status_with_signal(t_sh *sh)
{
	if (g_signal)
	{
		sh->exit_status = 128 + g_signal;
		g_signal = 0;
	}
}
