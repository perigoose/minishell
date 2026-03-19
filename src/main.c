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

// TODO: At the end, free everything in shell
int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argv;
	(void)argc;
	init_minishell(&shell, envp);
	if (shell.is_interactive)
		sig_setup_parent_signals();
	shell_repl(&shell);
	if (shell.is_interactive)
		rl_clear_history();
	env_clear(shell.env);
	return (shell.exit_status);
}
