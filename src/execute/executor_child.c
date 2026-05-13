/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/04/03 15:36:20 by lrussier         ###   ########.fr       */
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

static char	*resolve_path(char *cmd, t_env *env)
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

static int	check_exec_access(char *path, char *cmd, t_sh *sh)
{
	if (is_directory(path))
		return (err_cmd_is_dir(cmd, sh));
	if (access(path, F_OK) == -1)
		return (err_cmd_no_such_file(cmd, sh));
	if (access(path, X_OK) == -1)
		return (err_cmd_no_permission(cmd, sh));
	return (0);
}

void	child_exit(char *path, char **envp, t_sh *sh, int status)
{
	free(path);
	ft_arrfree(envp);
	free_sh(sh);
	exit(status);
}

void	executor_child(t_cmd *cmd, t_sh *sh)
{
	char	*path;
	char	**envp;
	int		error;

	get_next_line(-1);
	if (!handle_redirections(cmd->redirs, sh))
		child_exit(NULL, NULL, sh, 1);
	if (!apply_assigns_to_env(&sh->env, cmd->assigns, 0))
		child_exit(NULL, NULL, sh, 1);
	if (!cmd->argv || !cmd->argv[0])
		child_exit(NULL, NULL, sh, 0);
	if (!*cmd->argv[0])
		child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
	path = resolve_path(cmd->argv[0], sh->env);
	if (!path)
		child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
	error = check_exec_access(path, cmd->argv[0], sh);
	if (error)
		child_exit(path, NULL, sh, error);
	envp = env_list_to_array(sh->env);
	if (!envp)
		child_exit(path, NULL, sh, err_perror("env", sh));
	sig_setup_child_signals();
	execve(path, cmd->argv, envp);
	err_perror("execve", sh);
	child_exit(path, envp, sh, 126);
}
