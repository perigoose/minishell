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

int	g_signal = 0;

static void	init_minishell(t_shell *shell, char **envp)
{
	shell->env = env_init(envp);
	// SEB
	// TODO: inspect how much they're needed
	shell->exit_status = 0;
	shell->running = 1;
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_node	*ast;

	(void)argv;
	(void)argc;
	set_up_parent_signals();
	init_minishell(&shell, envp);
	// TODO: Is this logic really necessary?
	while (shell.running)
	{
		build_prompt(&shell);
		line = readline(shell.prompt);
		if (!line)
			builtin_exit(&shell, NULL);
		if (!*line)
		{
		  // Q: Is freeing actually necessary here?
			free(line);
			continue ;
		}
		if (*line)
			add_history(line);
		if (g_signal)
		{
			shell.exit_status = g_signal;
			g_signal = 0;
		}
		tokens = lexer(line);
		free(line);
		ast = parse_and_or(&tokens);
		if (!ast || collect_heredocs(ast, &shell) == FAILURE)
		{
			ft_putendl_fd("failure (main)", 2);
			// TODO: free ast if needed
			continue ;
		}
		shell.exit_status = exec_node(ast, &shell);
		free(shell.prompt);
	}
	rl_clear_history();
	// TODO: Free everything in shell
	// free(shell.prompt);
	// env_clear(shell.env);
	return (0);
	// return (shell.exit_status);
}
