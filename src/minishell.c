/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/26 15:24:43 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char *get_env_variable(char *var, t_env *env)
{
	int var_len;

	var_len = ft_strlen(var);
	while (env && ft_strncmp(var, env->key, var_len + 1))
		env = env->next;
	if (!env)
		return (NULL);
	return (env->value);
}

char *set_prompt(t_env *env)
{
	char	*user;
	char	*prompt;

	user = get_env_variable("USE", env);
	if (!user)
		user = "user";
	prompt = ft_strjoin(user, "@minishell $ ");
	// if malloc error: free everything and exit
	return (prompt);
}

int	main(int argc, char **argv, char **envp)
{
	char	*prompt;
	char	*line;
	t_env	*env;

	(void)argv;
	(void)argc;
	(void)env;
    // function to ignore Ctrl-\ Ctrl-C Ctrl-Z signals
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
			ft_printf("exit\n");
			return (1);
		}
		if (*line)
			add_history(line);
		// -> Gerer les lignes vides dans le parsing
		lexer(line);
		// execute_command();
		free(line);
	}
	// Prevent leaks:
	// rl_clear_history();
	// free env
	free(prompt); // -> And handle dangling ?
	return (0);
}
