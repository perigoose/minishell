/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   repl.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 15:06:27 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 13:41:35 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_exit_status_with_signal(t_sh *sh)
{
	if (g_signal)
	{
		sh->exit_status = 128 + g_signal;
		g_signal = 0;
	}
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
		sh->exit_status = process_command_line(line, sh);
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
