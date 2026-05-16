/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_line.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 15:05:12 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 13:42:17 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*read_line_interactive(t_sh *sh)
{
	char	*line;

	sh->prompt = build_prompt(sh);
	if (sh->prompt)
		line = readline(sh->prompt);
	else
		line = readline("mish $ ");
	free(sh->prompt);
	sh->prompt = NULL;
	return (line);
}

char	*read_line_non_interactive(void)
{
	char	*line;
	int		len;

	line = get_next_line(STDIN_FILENO);
	if (!line)
		return (NULL);
	len = ft_strlen(line);
	if (line[len - 1] == '\n')
		line[len - 1] = '\0';
	return (line);
}
