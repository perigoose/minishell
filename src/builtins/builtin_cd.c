/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 15:00:40 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/10 15:47:25 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_cd_path(t_shell *shell, char **argv)
{
	char	*path;

	if (!argv[1] || (argv[1][0] == '~' && !argv[1][1]))
	{
		path = get_env_variable_value("HOME", shell->env);
		if (!path)
		{
			ft_putendl_fd("mish: cd: HOME not set", 2);
			return (NULL);
		}
	}
	// NOTE: It works now! Check in the AST how we manage to keep a null string
	else if (!*argv[1])
	{
		ft_putendl_fd("mish: cd: null directory", 2);
		return (NULL);
	}
	else if (argv[1][0] == '-' && !argv[1][1])
	{
		path = get_env_variable_value("OLDPWD", shell->env);
		if (!path)
		{
			ft_putendl_fd("mish: cd: OLDPWD not set", 2);
			return (NULL);
		}
		ft_putendl_fd(path, 2);
	}
	else
		path = argv[1];
	return (path);
}

// TODO: mutualize with exit function ?
static int	err_cd_too_many_arguments(t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putendl_fd("cd: too many arguments", 2);
	return (2);
}

// TODO: find a better name
static int	err_cd_perror(char **argv, t_shell *shell)
{
	ft_putstr_fd("mish: ", 2);
	if (!shell->is_interactive)
		ft_dprintf(2, "line %d: ", shell->line_number);
	ft_putstr_fd("cd: ", 2);
	perror(argv[1]);
	return (1);
}

int	builtin_cd(t_shell *shell, char **argv)
{
	char	*path;
	char	cwd[PATH_MAX];

	if (argv[1] && argv[2])
		return (err_cd_too_many_arguments(shell));
	path = get_cd_path(shell, argv);
	if (!path)
		return (1);
	getcwd(cwd, PATH_MAX);
	if (chdir(path) == -1)
		return(err_cd_perror(argv, shell));
	env_set(&shell->env, "OLDPWD", cwd, 1);
	getcwd(cwd, PATH_MAX);
	env_set(&shell->env, "PWD", cwd, 1);
	return (0);
}
