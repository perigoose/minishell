/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 16:28:50 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 16:28:50 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_minishell(t_shell *shell, char **envp)
{
	shell->env = env_init(envp);
	set_prompt(shell);
}

// TODO: Implement the non-interactive mode ?
// 	- `echo 'ls' | ./minishell` somewhat works, but differs from bash
// 	- same for '< script.sh ./minishell'
// 	- apparently, `./minishell -c "ls"` is not expected
int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_node	*ast;

	(void)argv;
	(void)argc;
	// TODO: Add a function here to ignore Ctrl-\, Ctrl-C & Ctrl-Z signals
	init_minishell(&shell, envp);
	while (1)
	{
		line = readline(shell.prompt);
		if (!line)
			builtin_exit();
		if (!*line)
		{
			// Q: Is freeing actually necessary here?
			free(line);
			continue;
		}
		if (*line)
			add_history(line);
		tokens = lexer(line);
		free(line);
		ast = parse_and_or(&tokens);
		shell.exit_status = exec_node(ast, &shell);
	}
	rl_clear_history();
	// TODO: Free everything in shell
	return (0);
}
