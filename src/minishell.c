/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/24 10:12:03 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **envp)
{
	char	*user;
	char	*prompt;
	char	*line;
	t_env	*env;

	(void)argv;
	(void)argc;
	(void)env;
	env = env_init(envp);
	user = getenv("USER");
	if (!user)
		user = "user";
	prompt = ft_strjoin(user, "@minishell $ ");
	while (1)
	{
		line = readline(prompt);
		if (!line)
			return (1);
		if (line && !*line)
			continue ;
		// if (line && *line)
		// 	add_history(line);
		free(line);
	}
	// Prevent leaks:
	// rl_clear_history();
	// free(prompt);
	return (0);
}
