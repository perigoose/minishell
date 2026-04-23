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
static int	parse_and_execute_line(char *line, t_sh *sh)
{
	t_token	*tokens;
	t_node	*ast;
	int		status;

	tokens = lexer(line);
	if (!syntax_check(tokens, line, sh))
		return(free_tokens(tokens), 2);
	ast = parser(&tokens);
	free_tokens(tokens);
	if (!ast)
		return (1);
	if (!collect_heredocs(ast, sh))
	{
		free_ast(ast);
		return (err_heredoc_tmp(sh));
	}
	status = exec_node(ast, sh);
	free_ast(ast);
	return (status);
}

// `line` is NULL when EOF.
void	shell_repl(t_sh *sh)
{
	char	*line;

	while (sh->is_running)
	{
		if (sh->is_interactive)
			line = read_line_interactive(sh);
		else
			line = read_line_non_interactive();
		if (!line)
		{
			my_exit(NULL, sh);
			return ;
		}
		sh->line_number++;
		if (!*line)
		{
			free(line);
			continue ;
		}
		if (sh->is_interactive)
			add_history(line);
		sh->exit_status = parse_and_execute_line(line, sh);
		free(line);
		update_exit_status_with_signal(sh);
	}
}
