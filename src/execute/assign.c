/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assign.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 12:34:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/14 16:05:53 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_pure_assignement(t_cmd *cmd)
{
	int	i;

	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (0);
	i = 0;
	while (cmd->argv[i])
	{
		if (!ft_strchr(cmd->argv[i], '=') || !is_valid_identifier(cmd->argv[i]))
			return (0);
		i++;
	}
	return (1);
}

// TODO: peut-etre mettre cette fonction dans le builtin export aussi (car pas besoin de find_equal)
void	exec_pure_assignements(t_cmd *cmd, t_shell *shell)
{
	int		i;
	int		j;
	char	*key;
	char	*value;

	i = 0;
	while (cmd->argv[i])
	{
		j = 0;
		while (cmd->argv[i][j] != '=')
			j++;
		key = ft_substr(cmd->argv[i], 0, j);
		value = ft_strdup(cmd->argv[i] + j + 1);
		env_set(&shell->env, key, value, 0);
		free(key);
		free(value);
		i++;
	}
}
