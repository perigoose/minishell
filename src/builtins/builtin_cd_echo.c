/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd_echo.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 15:00:40 by sthirry           #+#    #+#             */
/*   Updated: 2026/02/24 16:48:16 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	set_pwd(t_shell *shell, char *key)
{
	char	cwd[PATH_MAX];

	if (getcwd(cwd, PATH_MAX))
		env_set(&shell->env, key, cwd, 1);
}

static char	*get_cd_path(t_shell *shell, char **argv)
{
	char	*path;

	if (!argv[1] || !argv[1][0])
	{
		path = get_env_variable_value("HOME", shell->env);
		if (!path)
			return (printf("cd: HOME not set\n"), NULL);
	}
	else if (argv[1][0] == '-' && !argv[1][1])
	{
		path = get_env_variable_value("OLDPWD", shell->env);
		if (!path)
			return (printf("cd: OLDPWD not set\n"), NULL);
		printf("%s\n", path);
	}
	else
		path = argv[1];
	return (path);
}

int	builtin_cd(t_shell *shell, char **argv)
{
	char	*path;

	path = get_cd_path(shell, argv);
	if (!path)
		return (shell->exit_status = 1);
	set_pwd(shell, "OLDPWD");
	if (chdir(path) != 0)
		return (perror("cd"), shell->exit_status = 1);
	set_pwd(shell, "PWD");
	return (shell->exit_status = 0);
}

static int	is_n(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-')
		return (0);
	i = 1;
	if (!arg[i])
		return (0);
	while (arg[i] == 'n')
		i++;
	if (arg[i] == '\0')
		return (1);
	return (0);
}

int	builtin_echo(t_shell *shell, char **argv)
{
	int	i;
	int	newline;

	i = 1;
	newline = 1;
	while (argv[i] && is_n(argv[i]))
	{
		newline = 0;
		i++;
	}
	while (argv[i])
	{
		printf("%s", argv[i]);
		if (argv[i + 1])
			printf(" ");
		i++;
	}
	if (newline)
		printf("\n");
	shell->exit_status = 0;
	return (0);
}
