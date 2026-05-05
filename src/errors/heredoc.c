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

void	err_heredoc_eof(t_sh *sh, t_redir *redir)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "warning: here-document at line %d ", sh->line_number);
	ft_dprintf(2, "delimited by end-of-file (wanted `%s')\n", redir->file);
}

// TODO: Fix with the correct error
int	err_heredoc_tmp(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("heredoc error(TMP)", 2);
	return (2);
}
