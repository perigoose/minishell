/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/27 12:53:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **envp)
{
	char	*prompt;
	char	*line;
	t_env	*env;
	char	*parsing_result;

	(void)argv;
	(void)argc;
	(void)env;
    // Add a function to ignore Ctrl-\ Ctrl-C Ctrl-Z signals
    // ignore_signal_for_shell();
	env = env_init(envp);
	prompt = set_prompt(env);
	while (1)
	{
		line = readline(prompt);
		if (!line)
		{
			// for ctrl + D
			// Does it work as expected ? Any other condition than ctrl-D that could make me enter this loop ?
			// Is it written on stdout or stderr ?
			// Is there a line break at the end ? It looks like it
			// La structure du beau minishell avec un receive_input est peut etre un peu plus jolie
			ft_printf("exit\n");
			return (1);
		}
		if (*line)
			add_history(line);
		if (ft_strncmp(line, "exit", 5))
			break ;
		// -> Gerer les lignes vides dans le parsing
		parsing_result = parse_line(line);
		printf("%s\n", parsing_result);
		// execute_command();
		free(line);
	}
	// Prevent leaks:
	// rl_clear_history();
	// free env
	free(prompt); // -> And handle dangling ?
	return (0);
}
