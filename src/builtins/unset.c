/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:53 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:02:45 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	my_unset(char **argv, t_sh *sh)
{
	argv++;
	while (*argv)
		remove_env_var(&sh->env, *argv++);
	return (0);
}
