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
	int	i;

	if (!str || !str[0])
		return (0);
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	i = 1;
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	// si on integrait le cas `export a`
    // if (str[i] == '=')
    //     return (1);
    // return (0);
	return (1);
}

static void	err_export(char *arg, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
	{
		ft_putstr_fd("line ", 2);
		ft_putstr_fd(ft_itoa(shell->line_number), 2);
		ft_putstr_fd(": ", 2);
	}
	ft_putstr_fd("export: `", 2);
	ft_putstr_fd(arg, 2);
	ft_putendl_fd("': not a valid identifier", 2);
}

static void	export_assign(t_shell *shell, char *arg)
{
	char	*eq;
	char	*key;
	char	*value;

	eq = ft_strchr(arg, '=');
	key = ft_substr(arg, 0, eq - arg);
	value = ft_strdup(eq + 1);
	env_set(&shell->env, key, value, 1);
	free(key);
	free(value);
}

static void	export_mark(t_shell *shell, char *arg)
{
	t_env	*node;

	node = get_env_variable(arg, shell->env);
	if (node)
		node->is_exported = 1;
	else
		env_add_back(&shell->env, env_new(ft_strdup(arg), ft_strdup(""), 1));
}

// TODO: investiguer le cas sans = (`export a`)
// Car il n'est pas verifie par is_valid_identifier
int	builtin_export(t_shell *shell, char **argv)
{
	int	i;
	int	status;

	if (!argv[1])
		return (print_export(shell));
	i = 1;
	status = 0;
	while (argv[i])
	{
		if (!is_valid_identifier(argv[i]))
		{
			err_export(argv[i], shell);
			status = 1;
		}
		else if (ft_strchr(argv[i], '='))
			export_assign(shell, argv[i]);
		else
			export_mark(shell, argv[i]);
		i++;
	}
	return (status);
}
