/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 13:51:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 13:41:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

int	main(int argc, char **argv, char **envp)
{
	t_sh	sh;

	(void)argv;
	(void)argc;
	if (!init_shell(&sh, envp))
		return (ft_putendl_fd("fatal: initialization failed", 2), 1);
	if (sh.is_interactive)
		sig_setup_parent_signals();
	shell_repl(&sh);
	get_next_line(-1);
	if (sh.is_interactive)
		rl_clear_history();
	free_env(sh.env);
	return (sh.exit_status);
}
