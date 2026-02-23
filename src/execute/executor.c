/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/23 15:55:09 by lrussier         ###   ########.fr       */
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

// NOTE: could also be named exec_child
// TODO: errors
//   - if command does not exist
//   - if command not found
// TODO: handle relative paths
// TODO: redirections
// TODO: exec builtins
// 			if (!handle_redirections(cmd->redirs))
// 				exit (1); (or return (1));  ?)
// TODO: Add checks for cmd->argv not NULL?
// TODO: Do we really need to recheck the path in this function?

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
