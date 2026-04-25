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

static int	parse_and_execute_line(char *line, t_sh *sh)
{
	t_token	*tokens;
	int		status;

	if (!lexer(line, &tokens))
		return (err_perror("lexer", sh));
	if (!tokens)
		return (0);
	if (!syntax_check(tokens, line, sh))
		return (free_tokens(tokens), 2);
	sh->ast = parser(&tokens);
	free_tokens(tokens);
	if (!sh->ast)
		return (err_perror("parser", sh));
	if (!collect_heredocs(sh->ast, sh))
		return (free_ast(sh->ast), sh->ast = NULL, err_heredoc_tmp(sh));
	status = exec_node(sh->ast, sh);
	free_ast(sh->ast);
	sh->ast = NULL;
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
