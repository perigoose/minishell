/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 15:11:09 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/02 15:11:09 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal = 0;

static void	init_minishell(t_shell *shell, char **envp)
{
	shell->env = env_init(envp);
	// SEB
	shell->exit_status = 0;
	// shell->running = 1;
	set_prompt(shell);
}

// TODO: Implement the non-interactive mode ?
//	- `echo 'ls' | ./minishell` somewhat works, but differs from bash
//	- same for '< script.sh ./minishell'
//	- apparently, `./minishell -c "ls"` is not expected
int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_node	*ast;
	char	**fake_argv_to_delete = NULL;

	(void)argv;
	(void)argc;
	set_up_parent_signals();
	init_minishell(&shell, envp);
	// while (shell.running)
	while (1)
	{
		line = readline(shell.prompt);
		if (!line)
			builtin_exit(&shell, fake_argv_to_delete);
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
		if (!ast || collect_heredocs(ast) == FAILURE)
		{
			ft_putendl_fd("failure (main)", 2);
			// TODO: free ast if needed
			continue ;
		}
		shell.exit_status = exec_node(ast, &shell);
	}
	rl_clear_history();
	// TODO: Free everything in shell
	// free(prompt);
	// env_clear(shell.env);
	return (0);
	// return (shell.exit_status);
}
