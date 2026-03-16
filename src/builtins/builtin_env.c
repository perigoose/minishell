/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 15:30:49 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/10 15:47:30 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(t_shell *shell)
{
	t_env	*current;

	current = shell->env;
	while (current)
	{
		// a-t-on besoin du filtre if (tmp->value) comme dans env_list_to_array ?
		if (current->is_exported)
			ft_dprintf(2, "%s=%s", current->key, current->value);
		current = current->next;
	}
	return (0);
}
