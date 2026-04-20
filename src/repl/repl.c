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

// TODO: on ne verifie nulle part que tokens existe bien ?
// 		 ou bien peut-etre dans les trefonds de l'ast? (c'est pas du early return..)
static int	parse_and_execute_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_node	*ast;
	int		status;

	tokens = lexer(line);
	if (!syntax_check(tokens, line, shell))
		return(free_tokens(tokens), 2);
	ast = parser(&tokens);
	free_tokens(tokens);
	if (!ast)
		return (1);
	if (!collect_heredocs(ast, shell))
	{
		free_ast(ast);
		return (err_heredoc_tmp(shell));
	}
	status = exec_node(ast, shell);
	free_ast(ast);
	return (status);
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
			my_exit(shell, NULL);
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
