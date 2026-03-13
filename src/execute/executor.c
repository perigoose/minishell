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

static char	*resolve_path(char *cmd, t_env *env)
{
	char	*path_var;
	char	**paths;
	char	*path;

	if (ft_strchr(cmd, '/'))
		return (cmd);
	path_var = get_env_variable_value("PATH", env);
	if (!path_var)
		return (NULL);
	paths = ft_split(path_var + 5, ':');
	if (!paths)
		return (NULL);
	path = select_first_valid_path(cmd, paths);
	free_array(paths);
	return (path);
}

static int	is_directory(const char *path)
{
	struct stat	buf;

	if (stat(path, &buf) == -1)
		return (0);
	return (S_ISDIR(buf.st_mode));
}

void	err_cmd_not_found(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: line ", 2);
	ft_putstr_fd(ft_itoa(shell->line_number), 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": command not found", 2);
	exit(127);
}

void	err_cmd_is_dir(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: line ", 2);
	ft_putstr_fd(ft_itoa(shell->line_number), 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": Is a directory", 2);
	exit(126);
}

void	err_cmd_no_such_file(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: line ", 2);
	ft_putstr_fd(ft_itoa(shell->line_number), 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": No such file or directory", 2);
	exit(127);
}

void	err_cmd_no_permission(t_cmd *cmd, t_shell *shell)
{
	ft_putstr_fd("mish: line ", 2);
	ft_putstr_fd(ft_itoa(shell->line_number), 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(cmd->argv[0], 2);
	ft_putendl_fd(": Permission denied", 2);
	exit(126);
}

// CHECK: Check nulls, empty... (cmd->argv, cmd->argv[0]) ?
// CHECK: Do we really need to recheck the path in this function?
// TODO: many leaks? Do we care as we are in a child process and the OS will free everything at exit ?
int	exec_simple_command(t_cmd *cmd, t_shell *shell)
{
	char	*path;
	char	**envp;

	set_up_child_signals();
	if (handle_redirections(cmd->redirs, shell) == FAILURE)
		exit(1);
	path = resolve_path(cmd->argv[0], shell->env);
	if (!path)
		err_cmd_not_found(cmd, shell);
	if (is_directory(path))
		err_cmd_is_dir(cmd, shell);
	if (access(path, F_OK) == -1)
		err_cmd_no_such_file(cmd, shell);
	if (access(path, X_OK) == -1)
		err_cmd_no_permission(cmd, shell);
	envp = env_list_to_array(shell->env);
	execve(path, cmd->argv, envp);
	// CHECK: When do we enter here ? Is it a 126 ?
	perror("execve");
	free_array(envp);
	if (path != cmd->argv[0])
		free(path);
	exit(126);
}
