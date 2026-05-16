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
	t_token	*cursor;
	int		status;

	if (!lexer(line, &tokens))
		return (err_perror("lexer", sh));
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
	if (!collect_hdc(sh->ast, sh))
		return (free_ast(sh->ast), sh->ast = NULL, ft_putstr_fd("\n", 1), 1);
	status = exec_node(sh->ast, sh);
	free_ast(sh->ast);
	sh->ast = NULL;
	return (status);
}

static void	update_lineno(t_sh *sh)
{
	char	*lineno;

	sh->line_nb++;
	sh->cmd_line_nb = sh->line_nb;
	lineno = ft_itoa(sh->cmd_line_nb);
	if (!lineno)
		return ;
	set_env_var(&sh->env, "LINENO", lineno, 0);
	free(lineno);
}

static int	handle_sigint_reset(t_sh *sh)
{
	if (!g_signal)
		return (0);
	dup2(sh->saved_stdin, STDIN_FILENO);
	update_exit_status_with_signal(sh);
	sh->line_nb++;
	return (1);
}

static void	process_line(char *line, t_sh *sh)
{
	update_lineno(sh);
	if (*line)
	{
		if (sh->is_interactive)
			add_history(line);
		sh->exit_status = parse_and_execute_line(line, sh);
	}
	else
		free(line);
	update_exit_status_with_signal(sh);
}

// `line` is NULL when EOF.
void	shell_repl(t_sh *sh)
{
	char	*line;

	sh->saved_stdin = dup(STDIN_FILENO);
	while (sh->is_running)
	{
		if (sh->is_interactive)
			line = read_line_interactive(sh);
		else
			line = read_line_non_interactive();
		if (!line)
		{
			if (handle_sigint_reset(sh))
				continue ;
			my_exit(NULL, sh);
			break ;
		}
		process_line(line, sh);
	}
	close(sh->saved_stdin);
}
