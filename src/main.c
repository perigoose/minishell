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
	// size_t or int?
	size_t	non_interactive_line_len;

	(void)argv;
	(void)argc;
	init_minishell(&shell, envp);
	if (shell.is_interactive)
		set_up_parent_signals();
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
		{
			line = get_next_line(STDIN_FILENO);
			if (line)
			{
				non_interactive_line_len = ft_strlen(line);
				if (non_interactive_line_len > 0 && line[non_interactive_line_len - 1] == '\n')
					line[non_interactive_line_len - 1] = '\0';
			}
		}
		// EOF (ctrl+D) en interactif
		// End of pipe / file en non-interactif
		if (!line)
			break ;
		if (!*line)
		{
			// free is necessary here because because a malloc has been done even with ""
			free(line);
			continue ;
		}
		if (shell.is_interactive && *line)
			add_history(line);
		if (g_signal)
		{
			shell.exit_status = g_signal;
			g_signal = 0;
		}
		tokens = lexer(line);
		// line not needed anymore once it has been tokenized
		free(line);
		ast = parse_and_or(&tokens);
		if (!ast || collect_heredocs(ast, &shell) == FAILURE)
		{
			shell.exit_status = 2;
			ft_putendl_fd("failure (main)", 2);
			ft_putendl_fd("msh: syntax error", 2);
			// TODO: free_ast(ast) if needed
			continue ;
		}
		shell.exit_status = exec_node(ast, &shell);
	}
	if (shell.is_interactive)
	{
		rl_clear_history();
		printf("exit\n"); // or use the builtin?
		// Should we return the exit status or 0 ?
	}
	// TODO: Free everything in shell
	// env_clear(shell.env);
	return (shell.exit_status);
}
