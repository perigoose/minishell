/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections_errors.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/03 13:52:13 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/03 13:52:24 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// TODO: function names are bad
int	err_redir_fd_issue(t_redir *redir, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	perror(redir->file);
	return (0);
}

int	err_redir_dup2(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	perror("dup2");
	return (0);
}

// Pas intelligent le concept de FAILURE ici
// (ni meme d'avoir un return car on l'utilise pas vraiment comme exit code)
int	err_redir_ambiguous(t_redir *redir, char **matches, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "%s: ambiguous redirect\n", redir->file);
	free_array(matches);
	return (FAILURE);
}

