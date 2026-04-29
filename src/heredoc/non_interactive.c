/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   non_interactive.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: evaristegalois <lrussier@student.42belgiu  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 13:53:47 by evaristegaloi     #+#    #+#             */
/*   Updated: 2026/04/29 13:53:47 by evaristegaloi    ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	handle_heredoc_non_interactive(t_redir *redir, t_sh *sh)
{
	int		pipefd[2];
	int		count;

	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		return (0);
	}
	count = heredoc_read_loop(redir, pipefd[1], sh, read_line_non_interactive);
	close(pipefd[1]);
	sh->line_number += count;
	redir->heredoc_fd = pipefd[0];
	return (1);
}
