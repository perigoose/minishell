/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 19:08:16 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/23 19:08:16 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Assign done before a command? -> exported to the child's process
// Does not apply for builtins
int	apply_assigns_to_env(t_env **env, char **assigns, int exported)
{
	int	i;

	i = 0;
	while (assigns && assigns[i])
		if (!parse_and_set_env_var(env, assigns[i++], exported))
			return (0);
	return (1);
}
