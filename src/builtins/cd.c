/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 14:50:27 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/17 18:31:38 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_home_path(t_shell *shell)
{
	char	*path;

	path = get_env_var_value(shell->env, "HOME");
	if (!path)
		return (err_cd_home_not_set(shell), NULL);
	return (path);
}

char	*get_old_pwd_path(t_shell *shell)
{
	char	*path;

	path = get_env_var_value(shell->env, "OLDPWD");
	if (!path)
		return (err_cd_oldpwd_not_set(shell), NULL);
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

// TODO: a mon avis les 2 derniers perror envoient pas le bon argument
// 		 faut peut etre revenir au truc de base
int	my_cd(t_cmd *cmd, t_shell *shell)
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
	set_env_var(&shell->env, "OLDPWD", cwd, 1);
	getcwd(cwd, PATH_MAX);
	set_env_var(&shell->env, "PWD", cwd, 1);
	return (0);
}
