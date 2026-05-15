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

// No fork: SIGINT terminates the script, line_nb advances live.
int	prepare_hdc_non_interactive(t_redir *redir, t_sh *sh)
{
	int	wfd;
	int	rfd;
	int	status;

	if (!create_hdc_tempfile(&wfd, &rfd))
		return (err_perror("pipe", sh), 0);
	status = read_hdc(redir, wfd, sh, read_line_non_interactive);
	close(wfd);
	if (!status)
		return (close(rfd), 0);
	redir->hdc_fd = rfd;
	return (1);
}
