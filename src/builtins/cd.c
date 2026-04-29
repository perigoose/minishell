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

static char	*get_home_path(t_sh *sh)
{
	char	*path;

	path = get_env_var_value(sh->env, "HOME");
	if (!path)
		return (err_cd_home_not_set(sh), NULL);
	return (path);
}

static char	*get_old_pwd_path(t_sh *sh)
{
	char	*path;

	path = get_env_var_value(sh->env, "OLDPWD");
	if (!path)
		return (err_cd_oldpwd_not_set(sh), NULL);
	ft_putendl_fd(path, 1);
	return (path);
}

// QU: else if (!*argv[1]) -> check in AST how we manage to keep a null string
static char	*get_cd_path(t_sh *sh, t_cmd *cmd)
{
	char	**argv;

	argv = cmd->argv;
	if (!argv[1] || (argv[1][0] == '~' && !argv[1][1] && !was_quoted(cmd, 1)))
		return (get_home_path(sh));
	else if (!*argv[1])
		return (err_cd_null_directory(sh));
	else if (argv[1][0] == '-' && !argv[1][1])
		return (get_old_pwd_path(sh));
	return (argv[1]);
}

int	my_cd(t_cmd *cmd, t_sh *sh)
{
	char	*path;
	char	cwd[PATH_MAX];

	if (cmd->argv[1] && cmd->argv[2])
		return (err_cd_too_many_arguments(sh));
	path = get_cd_path(sh, cmd);
	if (!path)
		return (1);
	getcwd(cwd, PATH_MAX);
	if (chdir(path) == -1)
		return (err_cd_chdir(cmd->argv, sh));
	if (!set_env_var(&sh->env, "OLDPWD", cwd, 1))
		return (err_perror("cd", sh));
	getcwd(cwd, PATH_MAX);
	if (!set_env_var(&sh->env, "PWD", cwd, 1))
		return (err_perror("cd", sh));
	return (0);
}
