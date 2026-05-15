/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 15:09:18 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/04 15:09:18 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	err_heredoc_eof(t_redir *redir, int hdc_start_line_nb, t_sh *sh)
{
	ft_putstr_fd("mish: ", 2);
	if (!sh->is_interactive)
		ft_dprintf(2, "line %d: ", sh->line_nb);
	ft_dprintf(2, "warning: here-document at line %d ", hdc_start_line_nb);
	ft_dprintf(2, "delimited by end-of-file (wanted `%s')\n", redir->file);
	return (1);
}
