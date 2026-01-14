/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:05:54 by lrussier          #+#    #+#             */
/*   Updated: 2026/01/14 18:07:56 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


int	main(void)
{
	char	*user;
	char	*prompt;
	char	*line;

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
		if (line && *line)
		{
			add_history(line);
			parse_line(line);
		}
		free(line);
	}
	// Prevent leaks:
	// rl_clear_history();
	// free(prompt);
	return (0);
}
