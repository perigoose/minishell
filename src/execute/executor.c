/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 11:56:08 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

int	is_builtin(char *cmd_name)
{
	return (!ft_strncmp("echo", cmd_name, 5)
		|| !ft_strncmp("cd", cmd_name, 5)
		|| !ft_strncmp("pwd", cmd_name, 5)
		|| !ft_strncmp("export", cmd_name, 5)
		|| !ft_strncmp("unset", cmd_name, 5)
		|| !ft_strncmp("env", cmd_name, 5)
		|| !ft_strncmp("exit", cmd_name, 5));
}

// TODO: exec_builtin
static int	exec_builtin(t_cmd *cmd, t_shell *ctx)
{
	if (!ft_strncmp("echo", cmd->argv[0], 5))
		builtin_echo(cmd, ctx);
	else if (!ft_strncmp("cd", cmd->argv[0], 5))
		builtin_cd(cmd, ctx);
	else if (!ft_strncmp("pwd", cmd->argv[0], 5))
		builtin_pwd(cmd, ctx);
	else if (!ft_strncmp("export", cmd->argv[0], 5))
		builtin_export(cmd, ctx);
	else if (!ft_strncmp("unset", cmd->argv[0], 5))
		builtin_unset(cmd, ctx);
	else if (!ft_strncmp("env", cmd->argv[0], 5))
		builtin_env(cmd, ctx);
	else if (!ft_strncmp("exit", cmd->argv[0], 5))
		builtin_exit();
	return (1);
}

// TODO: Errors (command not found, permissions...)
// TODO: Relative paths
// TODO: Redirections
// TODO: Add checks for cmd->argv not NULL?
// TODO: Do we really need to recheck the path in this function?
// TODO: We might need to remove builtin logic from here and directly add it to the path
// NOTE: Alternative_name: exec_child
int	exec_simple_command(t_cmd *cmd, t_shell *ctx)
{
	char	*path;
	char	**envp;

	if (is_builtin(cmd->argv[0]))
		return (exec_builtin(cmd, ctx));
	if (ft_strchr(cmd->argv[0], '/'))
		path = cmd->argv[0];
	else
		path = find_path(cmd->argv[0], ctx->env);
	if (!path || access(path, X_OK))
		cmd_error(cmd->argv);
	envp = env_list_to_array(ctx->env);
	execve(path, cmd->argv, envp);
	perror("execve");
	free_array(envp);
	if (path != cmd->argv[0])
		free(path);
	exit(NUMBER);
}
