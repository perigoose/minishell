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
	shell->exit_status = 0;
	shell->running = 1;
	shell->is_interactive = isatty(STDIN_FILENO);
	shell->line_number = 0;
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_node	*ast;
	int		non_interactive_line_len;

	(void)argv;
	(void)argc;
	init_minishell(&shell, envp);
	if (shell.is_interactive)
		set_up_parent_signals();
	while (shell.running)
	{
		if (shell.is_interactive)
		{
			build_prompt(&shell);
			line = readline(shell.prompt);
			shell.line_number++;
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
				shell.line_number++;
			}
		}
		// EOF (ctrl+D) en interactif
		// End of pipe / file en non-interactif
		if (!line)
		{
			builtin_exit(&shell, NULL);
			break ;
		}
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
		free(line);
		ast = parse_and_or(&tokens);
		if (!ast || collect_heredocs(ast, &shell) == FAILURE)
		{
			shell.exit_status = 2;
			ft_putendl_fd("failure (main)", 2);
			ft_putendl_fd("mish: syntax error", 2);
			// TODO: free_ast(ast) if needed
			continue ;
		}
		shell.exit_status = exec_node(ast, &shell);
	}
	if (shell.is_interactive)
		rl_clear_history();
	// QU: When we exit, do we return the exit status or 0 to the next shell?
	// TODO: Free everything in shell
	// env_clear(shell.env);
	return (shell.exit_status);
}
