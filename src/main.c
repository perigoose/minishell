/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 13:51:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/04 13:51:33 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argv;
	(void)argc;
	if (!init_minishell(&shell, envp))
		return(ft_putendl_fd("fatal: initialization failed", 2), 1);
	if (shell.is_interactive)
		sig_setup_parent_signals();
	shell_repl(&shell);
	if (shell.is_interactive)
		rl_clear_history();
	free_env(shell.env);
	return (shell.exit_status);
}
