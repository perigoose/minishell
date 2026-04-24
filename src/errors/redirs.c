/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 13:52:13 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:35:07 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	err_redir_ambiguous(t_redir *redir, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: ambiguous redirect\n", redir->file);
}

void	err_redir_dup2(t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror("dup2");
}

void	err_redir_perror(t_redir *redir, t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror(redir->file);
}
