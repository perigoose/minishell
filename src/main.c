/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 18:36:03 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 23:09:55 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_minishell(t_shell *ctx, char **envp)
{
	ctx->env = env_init(envp);
	set_prompt(ctx);
}

// NOTE: exit() has to handle custom exit codes ("exit 42") and spaces ("exit  " -> this should already be handled by the lexer)
static void	builtin_exit()
{
	ft_putstr_fd("exit\n", 2);
	exit(0);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	ctx;
	char	*line;
	t_token	*tokens;
	t_node	*ast;

	(void)argv;
	(void)argc;
	// TODO: Add a function to ignore Ctrl-\, Ctrl-C & Ctrl-Z signals
	// ignore_signal_for_shell();
	init_minishell(&ctx, envp);
	while (1)
	{
		// TODO: protect the malloc
		line = readline(ctx.prompt);
		if (!line)
			builtin_exit();
		if (*line)
			add_history(line);
		tokens = lexer(line);
		ast = parse_and_or(&tokens);
		ctx.exit_status = exec_node(ast, &ctx);
		free(line);
	}
	rl_clear_history();
	// free everything in ctx (prompt, env...)
	return (0);
}
