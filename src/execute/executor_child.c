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

// if an assign is done before a command, it will be exported
// to the child's process
// Does not apply for builtins
// TODO: je pense pas que cette fonction devrait etre ici car aussi utilisee dans pipe
int	apply_assigns_to_env(t_env **env, char **assigns, int exported)
{
	int	i;

	i = 0;
	while (assigns && assigns[i])
		if (!parse_and_set_env_var(env, assigns[i++], exported))
			return (0);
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

static char	*resolve_path(char *cmd, t_env *env)
{
	char	*path_var;
	char	**paths;
	char	*path;

	if (ft_strchr(cmd, '/'))
		return (cmd);
	path_var = get_env_var_value(env, "PATH");
	if (!path_var)
		return (NULL);
	paths = ft_split(path_var, ':');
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

// Child executes the command (failure -> exit, success -> execve replaces everything)
// CHECK: Check nulls, empty... (cmd->argv, cmd->argv[0]) ?
// CHECK: Do we really need to recheck the path in this function?
// TODO: many leaks? Do we care as we are in a child process and the OS will free everything at exit ?
int	executor_child(t_cmd *cmd, t_shell *shell)
{
	char	*path;
	char	**envp;

	// TODO: peut-etre plutot le mettre JUSTE avant le lancement de execve ?
	sig_setup_child_signals();
	if (!handle_redirections(cmd->redirs, shell))
		exit(1);
	// CHECK: Verifier les conditions necessaires en fonction de expand_argv
	// CHECK: I check for "" because argv is not emptied?
	if (!apply_assigns_to_env(&shell->env, cmd->assigns, 0))
		exit (1);
	if (!cmd->argv || !cmd->argv[0] || !*cmd->argv[0])
		exit(0);
	path = resolve_path(cmd->argv[0], shell->env);
	if (!path)
		exit(err_cmd_not_found(cmd->argv[0], shell));
	if (is_directory(path))
		exit(err_cmd_is_dir(cmd->argv[0], shell));
	if (access(path, F_OK) == -1)
		exit(err_cmd_no_such_file(cmd->argv[0], shell));
	if (access(path, X_OK) == -1)
		exit(err_cmd_no_permission(cmd->argv[0], shell));
	envp = env_list_to_array(shell->env);
	execve(path, cmd->argv, envp);
	// CHECK: When do we enter here ? Is it a 126 ?
	perror("execve");
	free_array(envp);
	if (path != cmd->argv[0])
		free(path);
	exit(126);
}
