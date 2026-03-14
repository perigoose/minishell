/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unexported_variables.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 12:34:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/14 12:34:43 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// node->cmd->argv[0]

int	handle_unexported_variables(char **argv, t_shell *shell)
{
	while (*argv)
	{
		if (ft_strchr(node->cmd->argv[0], '='))
			return ;

		if (!is_valid_identifier(str))
			return(err_cmd_not_found(str, shell));
		env_set(&shell->env, , char *value, int exported)
		return (0);
		// on return l'exit status
	}
}
