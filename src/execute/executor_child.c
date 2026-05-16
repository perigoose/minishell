/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/05/16 14:24:40 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	child_exit(char *path, char **envp, t_sh *sh, int status)
{
	free(path);
	ft_arrfree(envp);
	free_sh(sh);
	exit(status);
}

void	close_inherited_fds(t_sh *sh)
{
	if (sh->saved_stdin >= 0)
	{
		close(sh->saved_stdin);
		sh->saved_stdin = -1;
	}
}

static void	setup_child_exec(t_cmd *cmd, t_sh *sh)
{
	close_inherited_fds(sh);
	get_next_line(-1);
	sig_setup_child_signals();
	if (!handle_redirections(cmd->redirs, sh))
		child_exit(NULL, NULL, sh, 1);
	if (!apply_assigns_to_env(&sh->env, cmd->assigns, 0))
		child_exit(NULL, NULL, sh, 1);
	if (!cmd->argv || !cmd->argv[0])
		child_exit(NULL, NULL, sh, 0);
	if (!*cmd->argv[0])
		child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
}

static char	*resolve_and_check(t_cmd *cmd, t_sh *sh)
{
	char	*path;
	int		error;

	path = resolve_path(cmd->argv[0], sh->env);
	if (!path)
		child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
	error = check_exec_access(path, cmd->argv[0], sh);
	if (error)
		child_exit(path, NULL, sh, error);
	return (path);
}

void	executor_child(t_cmd *cmd, t_sh *sh)
{
	char	*path;
	char	**envp;

	setup_child_exec(cmd, sh);
	path = resolve_and_check(cmd, sh);
	envp = env_list_to_array(sh->env);
	if (!envp)
		child_exit(path, NULL, sh, err_perror("env", sh));
	execve(path, cmd->argv, envp);
	err_perror("execve", sh);
	child_exit(path, envp, sh, 126);
}
