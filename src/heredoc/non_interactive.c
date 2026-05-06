/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   non_interactive.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:09:29 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:09:29 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// No fork in non-interactive: SIGINT default behavior (kill shell)
// is what we want. heredoc_read_loop increments parent's
// sh->line_number directly, so err_heredoc_eof gets the right value.
int	handle_hdc_non_interactive(t_redir *redir, t_sh *sh)
{
	int	write_fd;
	int	read_fd;
	int	ok;

	if (!create_hdc_tempfile(&write_fd, &read_fd))
		return (err_perror("pipe", sh), 0);
	ok = hdc_read_loop(redir, write_fd, sh, read_line_non_interactive);
	close(write_fd);
	if (!ok)
		return (close(read_fd), 0);
	redir->hdc_fd = read_fd;
	return (1);
}
