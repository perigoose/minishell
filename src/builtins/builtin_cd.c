/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_cd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:27 by lrussier          #+#    #+#             */
/*   Updated: 2026/03/19 14:50:27 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_home_path(t_shell *shell)
{
	char	*path;

	path = get_env_variable_value("HOME", shell->env);
	if (!path)
	{
		ft_putendl_fd("mish: cd: HOME not set", 2);
		return (NULL);
	}
	return (path);
}

char	*get_old_pwd_path(t_shell *shell)
{
	char	*path;

	path = get_env_variable_value("OLDPWD", shell->env);
	if (!path)
	{
		ft_putendl_fd("mish: cd: OLDPWD not set", 2);
		return (NULL);
	}
	ft_putendl_fd(path, 1);
	return (path);
}

// QU: else if (!*argv[1]) -> check in AST how we manage to keep a null string
static char	*get_cd_path(t_shell *shell, t_cmd *cmd)
{
	char	**argv = cmd->argv;

	if (!argv[1] || (argv[1][0] == '~' && !argv[1][1] && !was_quoted(cmd, 1)))
		return (get_home_path(shell));
	else if (!*argv[1])
		return (err_cd_null_directory(shell));
	else if (argv[1][0] == '-' && !argv[1][1])
		return (get_old_pwd_path(shell));
	return (argv[1]);
}

int	builtin_cd(t_shell *shell, t_cmd *cmd)
{
	char	*path;
	char	cwd[PATH_MAX];

	if (cmd->argv[1] && cmd->argv[2])
		return (err_cd_too_many_arguments(shell));
	path = get_cd_path(shell, cmd);
	if (!path)
		return (1);
	getcwd(cwd, PATH_MAX);
	if (chdir(path) == -1)
		return (err_cd_perror(cmd->argv, shell));
	env_set(&shell->env, "OLDPWD", cwd, 1);
	getcwd(cwd, PATH_MAX);
	env_set(&shell->env, "PWD", cwd, 1);
	return (0);
}
