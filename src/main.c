/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 17:52:36 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_minishell(t_shell *ctx, char **envp)
{
	set_prompt(ctx);
	ctx-> env = env_init(envp);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	ctx;
	char	*line;

	(void)argv;
	(void)argc;
    // Add a function to ignore Ctrl-\ Ctrl-C Ctrl-Z signals
    // ignore_signal_for_shell();
	init_minishell(&ctx, envp);
	while (1)
	{
		line = readline(ctx.prompt);
		// for ctrl + D
		// Does it work as expected ? Any other condition than ctrl-D that could make me enter this loop ?
		// Is it written on stdout or stderr ?
		// Is there a line break at the end ? It looks like it
		// La structure du beau minishell avec un receive_input est peut etre un peu plus jolie
		if (!line)
		{
			ft_printf("exit\n");
			return (1);
		}
		if (*line)
			add_history(line);
		if (ft_strncmp(line, "exit", 5))
			break ;
		// -> Gerer les lignes vides dans le parsing
		lex_line(line);
		// printf("%s\n", parsing_result);
		// execute_command();
		free(line);
	}
	// CLEANUP in the end or at the end of each cycle ?
	// rl_clear_history();
	// free everything in ctx (prompt, env...)
	return (0);
}
