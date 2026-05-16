/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_line.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/16 11:57:20 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 15:23:15 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	build_ast(char *line, t_sh *sh)
{
	t_token	*tokens;
	t_token	*cursor;

	if (!lexer(line, &tokens, sh))
	{
		if (sh->lex_syntax_err)
			return (sh->lex_syntax_err = 0, free(line), 2);
		return (err_perror("lexer", sh));
	}
	if (!tokens)
		return (free(line), 0);
	if (!syntax_check(tokens, line, sh))
		return (free(line), free_tokens(tokens), 2);
	free(line);
	cursor = tokens;
	sh->ast = parser(&cursor);
	free_tokens(tokens);
	if (!sh->ast)
		return (err_perror("parser", sh));
	return (-1);
}

static int	execute_command(t_sh *sh)
{
	int	status;

	if (!collect_hdc(sh->ast, sh))
		return (free_ast(sh->ast), sh->ast = NULL, ft_putstr_fd("\n", 1), 1);
	status = exec_node(sh->ast, sh);
	free_ast(sh->ast);
	sh->ast = NULL;
	return (status);
}

int	process_command_line(char *line, t_sh *sh)
{
	int	status;

	status = build_ast(line, sh);
	if (status != -1)
		return (status);
	return (execute_command(sh));
}
