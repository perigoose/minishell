/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/20 13:55:15 by lrussier         ###   ########.fr       */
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
	return (1);
}

static int	is_builtin(char *cmd_name)
{
	return (!ft_strncmp("echo", cmd_name, 5)
		|| !ft_strncmp("cd", cmd_name, 5)
		|| !ft_strncmp("pwd", cmd_name, 5)
		|| !ft_strncmp("export", cmd_name, 5)
		|| !ft_strncmp("unset", cmd_name, 5)
		|| !ft_strncmp("env", cmd_name, 5)
		|| !ft_strncmp("exit", cmd_name, 5));
}

// TODO: errors
//   - if command does not exist
//   - if command not found
// TODO: handle relative paths
int	exec_simple_command(t_cmd *cmd, t_shell *ctx)
{
	char	*path;
	char	**envp;

	// TODO:
	if (!handle_redirections(cmd->redirs))
		exit (1);
	// add a check for cmd->argv not NULL?
	if (is_builtin(cmd->argv[0]))
		exit(exec_builtin(cmd, ctx));
	// add a check for cmd->argv not NULL?
	if (ft_strchr(cmd->argv[0], '/'))
		path = cmd->argv[0];
	else
		path = find_path(cmd->argv[0], ctx->env);
	// dois-je vraiment reverifier le path ici ?
	if (!path || access(path, X_OK))
	{
        // TODO: Gestion d'erreur propre
        // Si path est NULL -> "Command not found" -> exit(127)
        // Si access fail -> "Permission denied" -> exit(126)
		ft_putstr_fd("minishell: command not found: ", 2);
        ft_putendl_fd(cmd->argv[0], 2);
        exit(127);
	}
	envp = env_list_to_array(ctx->env);
	// issue because env is not char **
	execve(path, cmd->argv, envp);
	perror("execve");
    free_array(envp);
	if (path != cmd->argv[0])
		free(path);
	return (1);
}
