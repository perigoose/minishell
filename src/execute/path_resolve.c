/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path_resolve.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 07:19:40 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/13 07:19:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_first_valid_path(char *cmd, char **paths)
{
	int		i;
	char	*tmp_path;
	char	*path;

	i = 0;
	while (paths[i])
	{
		tmp_path = ft_strjoin(paths[i], "/");
		if (!tmp_path)
			return (NULL);
		path = ft_strjoin(tmp_path, cmd);
		free(tmp_path);
		if (!path)
			return (NULL);
		if (access(path, X_OK) == 0)
			return (path);
		free(path);
		i++;
	}
	return (NULL);
}

char	*resolve_path(char *cmd, t_env *env)
{
	char	*path_var;
	char	**paths;
	char	*path;

	if (ft_strchr(cmd, '/'))
		return (ft_strdup(cmd));
	path_var = get_env_var_value(env, "PATH");
	if (!path_var)
		return (NULL);
	paths = ft_split(path_var, ':');
	if (!paths)
		return (NULL);
	path = get_first_valid_path(cmd, paths);
	ft_arrfree(paths);
	return (path);
}

static int	is_directory(const char *path)
{
	struct stat	buf;

	if (stat(path, &buf) == -1)
		return (0);
	return (S_ISDIR(buf.st_mode));
}

int	check_exec_access(char *path, char *cmd, t_sh *sh)
{
	if (is_directory(path))
		return (err_cmd_is_dir(cmd, sh));
	if (access(path, F_OK) == -1)
		return (err_cmd_no_such_file(cmd, sh));
	if (access(path, X_OK) == -1)
		return (err_cmd_no_permission(cmd, sh));
	return (0);
}
