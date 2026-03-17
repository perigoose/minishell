/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   repl.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 15:06:27 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/17 15:08:11 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

// TODO: free_ast(ast) if ast was built and we had an error in collect_heredocs
static int	parse_and_execute_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_node	*ast;

	tokens = lexer(line);
	free(line);
	ast = parse_and_or(&tokens);
	if (!ast || collect_heredocs(ast, shell) == FAILURE)
		return (err_indefinite_to_update());
	return (exec_node(ast, shell));
}

// if (!line)
// interactive -> EOF (= ctrl+D), non-interactive -> End of pipe / file
void	shell_repl(t_shell *shell)
{
	char	*line;

	while (shell->running)
	{
		if (shell->is_interactive)
			line = read_line_interactive(shell);
		else
			line = read_line_non_interactive(shell);
		if (!line)
		{
			builtin_exit(shell, NULL);
			return ;
		}
		if (!*line)
		{
			free(line);
			continue ;
		}
		if (shell->is_interactive && *line)
			add_history(line);
		update_exit_status_with_signal(shell);
		shell->exit_status = parse_and_execute_line(line, shell);
	}
}
