/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/19 19:17:01 by lrussier         ###   ########.fr       */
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
	return (!ft_strncmp("echo", cmd_name, 5)
		|| !ft_strncmp("cd", cmd_name, 5)
		|| !ft_strncmp("pwd", cmd_name, 5)
		|| !ft_strncmp("export", cmd_name, 5)
		|| !ft_strncmp("unset", cmd_name, 5)
		|| !ft_strncmp("env", cmd_name, 5)
		|| !ft_strncmp("exit", cmd_name, 5));
}

/* **************************** */
/*             TODO             */
/* **************************** */

// int	exec_simple_command(t_cmd *cmd, t_shell *ctx)
// {
// 	char	*path;
//     char    **env_array; // <--- Nouveau
//
// 	// 1. Redirections
// 	if (!handle_redirections(cmd->redirs)) // Si ça fail (ex: fichier introuvable)
// 		exit(1);
//
// 	// 2. Builtins
// 	if (cmd->argv && is_builtin(cmd->argv[0])) // Vérifier argv[0] != NULL
// 	{
// 		// exec_builtin renvoie le status, on exit avec.
// 		exit(exec_builtin(cmd, ctx));
// 	}
//
// 	// 3. Commandes externes
//     // a. Convertir l'env
//     env_array = env_list_to_array(ctx->env);
//
//     // b. Trouver le chemin
// 	if (cmd->argv && ft_strchr(cmd->argv[0], '/'))
// 		path = cmd->argv[0]; // Chemin absolu ou relatif explicite
// 	else
// 		path = find_path(cmd->argv[0], env_array); // On cherche dans PATH
//
//     // c. Vérification et Exécution
// 	if (!path || access(path, X_OK) != 0)
// 	{
//         // TODO: Gestion d'erreur propre
//         // Si path est NULL -> "Command not found" -> exit(127)
//         // Si access fail -> "Permission denied" -> exit(126)
// 		ft_putstr_fd("minishell: command not found: ", 2);
//         ft_putendl_fd(cmd->argv[0], 2);
//         free_array(env_array);
//         exit(127);
// 	}
//
// 	execve(path, cmd->argv, env_array);
//
//     // d. Si on arrive ici, c'est que execve a échoué
// 	perror("execve");
//     free_array(env_array);
//     if (path != cmd->argv[0])
// 		free(path);
// 	exit(1); // Erreur générique
// }
// Note : Ta fonction find_path devra être légèrement adaptée pour prendre char **env_array (plus simple car tu as déjà ft_split) ou rester avec t_env comme tu l'as fait. Ta version actuelle avec t_env est très bien, garde-la ! Juste passe ctx->env.
//
// Intègre ces changements (surtout env_list_to_array et la correction de is_builtin) et dis-moi si ça compile !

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
