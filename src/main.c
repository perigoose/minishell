/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/06 16:54:04 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_minishell(t_shell *ctx, char **envp)
{
	ctx->env = env_init(envp);
	set_prompt(ctx);
}

void	print_tokens(t_token *tokens)
{
	const char *g_token_names[] = {
		"WORD",
		"SINGLE_QUOTED",
		"DOUBLE_QUOTED",
		"PIPE",
		"AND",
		"OR",
		"LEFT_PAREN",
		"RIGHT_PAREN",
		"REDIR_IN",
		"REDIR_OUT",
		"HEREDOC",
		"APPEND"
	};
	while (tokens)
	{
		printf("%s: %s\n", g_token_names[tokens->type], tokens->content);
		tokens = tokens->next;
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	ctx;
	char	*line;
	t_token	*tokens;

	(void)argv;
	(void)argc;
	(void)envp;
    // Add a function to ignore Ctrl-\ Ctrl-C Ctrl-Z signals
    // ignore_signal_for_shell();
	init_minishell(&ctx, envp);
	while (1)
	{
		line = readline(ctx.prompt);
		// for ctrl + D
		// Does it work as expected ? Looks like it !
		// Any other condition than ctrl-D that could make me enter this loop ? Probably not.
		// Should it be written on stdout or stderr ? I don't think the distinction exists in minishell (?).
		// Is there a line break at the end ? It looks like it.
		// -> La structure de yy, avec un receive_input est peut etre un peu plus jolie
		// TODO: protect the malloc
		if (!line)
		{
			// not printed on the correct line, but the line below
			ft_printf("%sexit\n", ctx.prompt);
			return (1);
		}
		if (!ft_strncmp(line, "exit", 5))
		{
			ft_printf("exit\n");
			break ;
		}
		// if (*line)
		// 	add_history(line);
		tokens = lexer(line);
		print_tokens(tokens);
		// execute_command();
		free(line);
	}
	// CLEANUP in the end or at the end of each cycle ?
	// rl_clear_history();
	// free everything in ctx (prompt, env...)
	return (0);
}
