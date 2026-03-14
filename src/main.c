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

static char	*read_line_interactive(t_shell *shell)
{
	char	*line;

	build_prompt(shell);
	line = readline(shell->prompt);
	shell->line_number++;
	free(shell->prompt);
	return (line);
}

static char	*read_line_non_interactive(t_shell *shell)
{
	char	*line;
	int		len;

	line = get_next_line(STDIN_FILENO);
	if (line)
	{
		len = ft_strlen(line);
		if (len > 0 && line[len - 1] == '\n')
			line[len - 1] = '\0';
		shell->line_number++;
	}
	return (line);
}

void	err_indefinite_to_update(t_shell *shell)
{
	shell->exit_status = 2;
	ft_putendl_fd("failure (main)", 2);
	ft_putendl_fd("mish: syntax error", 2);
	// TODO: free_ast(ast) if ast was built and we had an error in collect_heredocs
}

static void	shell_repl(t_shell *shell)
{
	char	*line;
	t_token	*tokens;
	t_node	*ast;

	while (shell->running)
	{
		if (shell->is_interactive)
			line = read_line_interactive(shell);
		else
			line = read_line_non_interactive(shell);
		// interactive -> EOF (= ctrl+D), non-interactive -> End of pipe / file
		if (!line)
		{
			builtin_exit(shell, NULL);
			break ;
		}
		if (!*line)
		{
			free(line);
			continue ;
		}
		if (shell->is_interactive && *line)
			add_history(line);
		if (g_signal)
		{
			shell->exit_status = g_signal;
			g_signal = 0;
		}
		tokens = lexer(line);
		free(line);
		ast = parse_and_or(&tokens);
		if (!ast || collect_heredocs(ast, shell) == FAILURE)
		{
			err_indefinite_to_update(shell);
			continue ;
		}
		shell->exit_status = exec_node(ast, shell);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argv;
	(void)argc;
	init_minishell(&shell, envp);
	if (shell.is_interactive)
		set_up_parent_signals();
	shell_repl(&shell);
	if (shell.is_interactive)
		rl_clear_history();
	// TODO: Free everything in shell
	// env_clear(shell.env);
	return (shell.exit_status);
}
