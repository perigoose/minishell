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

void	init_minishell(t_shell *shell, char **envp)
{
	// TODO: Protect malloc?
	shell->env = env_init(envp);
	shell->is_running = 1;
	shell->exit_status = 0;
	shell->line_number = 0;
	shell->is_interactive = isatty(STDIN_FILENO);
}

char	*read_line_interactive(t_shell *shell)
{
	char	*line;

	// TODO: Protect malloc?
	build_prompt(shell);
	line = readline(shell->prompt);
	free(shell->prompt);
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

int	err_indefinite_to_update(void)
{
	ft_putendl_fd("FAILURE (main)", 2);
	ft_putendl_fd("mish: syntax error", 2);
	return (33);
}
