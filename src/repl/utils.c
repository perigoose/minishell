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
	shell->env = env_init(envp);
	shell->running = 1;
	shell->exit_status = 0;
	shell->line_number = 0;
	shell->is_interactive = isatty(STDIN_FILENO);
}

void	update_exit_status_with_signal(t_shell *shell)
{
	if (g_signal)
	{
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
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
