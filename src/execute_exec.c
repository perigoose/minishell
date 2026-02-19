/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/18 19:38:12 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// To implement (SEB)
int	exec_builtin(t_cmd *cmd, t_shell *ctx)
{
	(void)cmd;
	(void)ctx;
	return (1);
}

static char	*select_first_valid_path(char *cmd, char **paths)
{
	int		i;
	char	*tmp_path;
	char	*path;

	i = -1;
	while (paths[++i])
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
	}
	return (NULL);
}

static char	*find_path(char *cmd, t_env *env)
{
	char	*path_var;
	char	**paths;
	char	*path;

	path_var = get_env_variable("PATH", env);
	if (!path_var)
		return (NULL);
	paths = ft_split(path_var + 5, ':');
	if (!paths)
		return (NULL);
	path = select_first_valid_path(cmd, paths);
	free_array(paths);
	return (path);
}

static int	handle_redirections(t_redir *redirs)
{
	(void)redirs;
	return 0;
}

static int	is_builtin(char *cmd_name)
{
	return (ft_strncmp("echo", cmd_name, 5)
		&& ft_strncmp("cd", cmd_name, 5)
		&& ft_strncmp("pwd", cmd_name, 5)
		&& ft_strncmp("export", cmd_name, 5)
		&& ft_strncmp("unset", cmd_name, 5)
		&& ft_strncmp("env", cmd_name, 5)
		&& ft_strncmp("exit", cmd_name, 5));
}

// errors TODO:
//   - if command does not exist
//   - if command not found
// TODO: handle relative paths
int	exec_simple_command(t_cmd *cmd, t_shell *ctx)
{
	char	*path;
	int		status;

	if (!handle_redirections(cmd->redirs))
		exit (1);
	if (is_builtin(cmd->argv[0]))
	{
		status = exec_builtin(cmd, ctx);
		exit(status);
	}
	if (ft_strchr(cmd->argv[0], '/'))
		path = cmd->argv[0];
	else
		path = find_path(cmd->argv[0], ctx->env);
	if (!path)
		stub_error();
	// issue because env is not char **
	execve(path, cmd->argv, ctx->env);
	if (path != cmd->argv[0])
		free(path);
	// throw an exec error
	stub_error();
	return (1);
}
