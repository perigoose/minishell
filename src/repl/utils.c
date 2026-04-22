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

static int set_shlvl(t_shell *shell)
{
	char	*shlvl_str;
	int 	shlvl_int;
	int		ret;

	shlvl_str = get_env_var_value(shell->env, "SHLVL");
	if (!shlvl_str)
		shlvl_int = 1;
	else
		shlvl_int = ft_atoi(shlvl_str) + 1;
	shlvl_str = ft_itoa(shlvl_int);
	if (!shlvl_str)
		return (0);
	ret = set_env_var(&shell->env, "SHLVL", shlvl_str, 1);
	free(shlvl_str);
	return (ret);
}

int	init_minishell(t_shell *shell, char **envp)
{
	shell->env = init_env(envp);
	if (!shell->env)
		return (0);
	if (!set_shlvl(shell))
		return (0);
	if (!set_env_var(&shell->env, "0", "mish", 0))
		return (0);
	shell->is_running = 1;
	shell->exit_status = 0;
	shell->line_number = 0;
	shell->is_interactive = isatty(STDIN_FILENO);
	return (1);
}

char	*read_line_interactive(t_shell *shell)
{
	char	*line;

	build_prompt(shell);
	line = readline(shell->prompt);
	free(shell->prompt);
	shell->prompt = NULL;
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

void	update_exit_status_with_signal(t_shell *shell)
{
	if (g_signal)
	{
		shell->exit_status = 128 + g_signal;
		g_signal = 0;
	}
}
