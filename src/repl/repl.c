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

// if (!line):
// interactive -> EOF (= ctrl+D), non-interactive -> End of pipe / file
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
		if (shell->is_interactive && *line)
			add_history(line);
		shell->exit_status = parse_and_execute_line(line, shell);
		update_exit_status_with_signal(shell);
	}
}
