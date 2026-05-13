/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assigns.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/22 15:05:22 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/22 15:21:15 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	cnt_assign_prefix(char **argv)
{
	int	n;

	n = 0;
	while (argv[n] && ft_strchr(argv[n], '=') && is_valid_identifier(argv[n]))
		n++;
	return (n);
}

int	exec_pure_assign(t_cmd *cmd, t_sh *sh)
{
	int		i;

	i = 0;
	while (cmd->assigns[i])
		if (!parse_and_set_env_var(&sh->env, cmd->assigns[i++], 0))
			return (1);
	return (0);
}

// Move leading assignment args from argv into cmd->assigns.
// argv: [a=1, b=2, echo, hi] -> assigns: [a=1, b=2], argv: [echo, hi]
int	split_assigns(t_cmd *cmd)
{
	int	n;
	int	i;

	n = cnt_assign_prefix(cmd->argv);
	if (n == 0)
		return (1);
	cmd->assigns = malloc(sizeof(char *) * (n + 1));
	if (!cmd->assigns)
		return (0);
	i = 0;
	while (i < n)
	{
		cmd->assigns[i] = cmd->argv[i];
		i++;
	}
	cmd->assigns[n] = NULL;
	i = 0;
	while (cmd->argv[n + i])
	{
		cmd->argv[i] = cmd->argv[n + i];
		i++;
	}
	cmd->argv[i] = NULL;
	return (1);
}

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
