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

static int	parse_and_execute_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_node	*ast;

	tokens = lexer(line);
	ast = parser(&tokens);
	free_tokens(tokens);
	if (!ast || collect_heredocs(ast, shell) == FAILURE)
	{
		free_ast(ast);
		return (err_syntax(shell));
	}
	return (execute_node(ast, shell));
}

// `line` is NULL when EOF.
void	shell_repl(t_shell *shell)
{
	char	*line;

	while (shell->is_running)
	{
		if (shell->is_interactive)
			line = read_line_interactive(shell);
		else
			line = read_line_non_interactive();
		if (!line)
		{
			builtin_exit(shell, NULL);
			return ;
		}
		shell->line_number++;
		if (!*line)
		{
			free(line);
			continue ;
		}
		if (shell->is_interactive)
			add_history(line);
		shell->exit_status = parse_and_execute_line(line, shell);
		free(line);
		update_exit_status_with_signal(shell);
	}
}
