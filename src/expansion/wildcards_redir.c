/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wildcards_redir.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:49:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 18:49:33 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int    handle_ambiguous(char *pattern, char **matches, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "%s: ambiguous redirect\n", pattern);
    free_array(matches);
    return (FAILURE);
}

int    expand_redir_wildcards(t_redir *redir, t_shell *shell)
{
    char    **matches;
    int     len;

    while (redir)
    {
        if (redir->type != HEREDOC)
        {
            // NOTE: We can check quotes here if needed??? quotes?
			printf("|%s|\n", redir->file);
            matches = get_wildcard_matches(redir->file);
            len = ft_arrlen(matches);
            if (len > 1)
                return (handle_ambiguous(redir->file, matches, shell));
            if (len == 1)
            {
                free(redir->file);
                redir->file = ft_strdup(matches[0]);
            }
            free_array(matches);
        }
        redir = redir->next;
    }
    return (SUCCESS);
}
