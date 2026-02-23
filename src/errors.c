/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 15:39:23 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 15:55:03 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cmd_error(char **args)
{
	ft_putstr_fd("minishell: ", 2);
	if (args[0])
		ft_putstr_fd(args[0], 2);
	ft_putendl_fd(": command not found", 2);
	// TEST: Test whether this creates a dangling pointee, as we exit just after
	// If so, we'll set args to NULL
	// TODO: A mon avis, il faut faire un error hangling plus general (on est pas juste sur du pipex)
	free_array(args);
	exit(127);
}
