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
	// TODO: Implemented by SEB, inspect how much they're needed
	shell->exit_status = 0;
	shell->running = 1;
	shell->is_interactive = isatty(STDIN_FILENO);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_node	*ast;

	(void)argv;
	(void)argc;
	if (shell.is_interactive)
		set_up_parent_signals();
	init_minishell(&shell, envp);
	// TODO: Is this logic really necessary?
	while (shell.running)
	{
		if (shell.is_interactive)
		{
			build_prompt(&shell);
			line = readline(shell.prompt);
			free(shell.prompt);
		}
		else
			line = readline(NULL);
		// EOF (ctrl+D) en interactif
		// End of pipe / file en non-interactif
		if (!line)
			// Continuer interactif
			// https://github.com/copilot/c/b63109f8-9182-4261-9b93-86c770779e49
			// apparemment la il faudrait plutot break que faire exit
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
	}
	rl_clear_history();
	// TODO: Free everything in shell
	// free(shell.prompt);
	// env_clear(shell.env);
	return (0);
	// return (shell.exit_status);
}

