/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_exec.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/14 16:28:33 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/14 16:34:22 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// https://github.com/copilot/c/166a52eb-6663-44cd-bd20-a21fb71225f7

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

static char	*find_path(char *cmd, char **envp)
{
	char	**paths;
	char	*path;

	while (*envp && ft_strncmp(*envp, "PATH=", 5) != 0)
		envp++;
	if (!*envp)
		return (NULL);
	paths = ft_split(*envp + 5, ':');
	if (!paths)
		return (NULL);
	path = select_first_valid_path(cmd, paths);
	free_array(&paths);
	return (path);
}

void	execute(char *cmd, char **envp)
{
	char	**args;
	char	*path;

	args = ft_split(cmd, ' ');
	if (!args)
		msg_error("ft_split failed");
	if (!args[0])
		cmd_error(args);
	if (ft_strchr(args[0], '/'))
		path = args[0];
	else
		path = find_path(args[0], envp);
	if (!path)
		cmd_error(args);
	execve(path, args, envp);
	if (path != args[0])
		free(path);
	exec_error(args);
}
