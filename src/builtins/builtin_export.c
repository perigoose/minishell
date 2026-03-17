/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 14:47:25 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/10 15:47:58 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(char *str)
{
	if (!str || !*str)
		return (0);
	if (!ft_isalpha(*str) && *str != '_')
		return (0);
	str++;
	while (*str && *str != '=')
	{
		if (!ft_isalnum(*str) && *str != '_')
			return (0);
		str++;
	}
    return (1);
}

static void	err_export(char *arg, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_dprintf(2, "export: `%s': not a valid identifier\n", arg);
}

// There is some duplication with env_init...
static void	export_assign(t_shell *shell, char *arg)
{
	char	*equal;
	char	*key;
	char	*value;

	equal = ft_strchr(arg, '=');
	key = ft_substr(arg, 0, equal - arg);
	value = ft_strdup(equal + 1);
	env_set(&shell->env, key, value, 1);
	free(key);
	free(value);
}

// Why mark ?
static void	export_mark(t_shell *shell, char *arg)
{
	t_env	*node;

	node = get_env_variable(arg, shell->env);
	if (node)
		node->is_exported = 1;
}

int	builtin_export(t_shell *shell, char **argv)
{
	int	status;

	if (!argv[1])
		return (print_export(shell));
	argv++;
	status = 0;
	while (*argv)
	{
		if (!is_valid_identifier(*argv))
		{
			err_export(*argv, shell);
			status = 1;
		}
		else if (ft_strchr(*argv, '='))
			export_assign(shell, *argv);
		else
			export_mark(shell, *argv);
		argv++;
	}
	return (status);
}
