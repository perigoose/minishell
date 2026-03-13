/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lrussier <lrussier@student.42belgium.be>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:41:43 by lrussier          #+#    #+#             */
/*   Updated: 2026/02/24 10:50:19 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_display_path(t_shell *shell)
{
	char	cwd[PATH_MAX];
	char	*home;
	int		home_len;
	char	*relative_path;

	if (!getcwd(cwd, sizeof(cwd)))
		ft_strlcpy(cwd, "(error when retrieving current working directory)", 50);
	home = get_env_variable_value("HOME", shell->env);
	if (!home)
		return (ft_strdup(cwd));
	home_len = ft_strlen(home);
	if (!ft_strncmp(cwd, home, home_len))
	{
		relative_path = ft_strjoin("~", cwd + home_len);
		return (relative_path);
	}
	// TODO: pourquoi ce chemin la? Il est pris dans quel cas ?
	return (ft_strdup(cwd));
}

// OPTIONAL: Replace "minishell" by hostname
// TODO: Utiliser un ft_strjoinfree a la place
void	build_prompt(t_shell *shell)
{
	char	*user;
	char	*cwd;

	user = get_env_variable_value("USER", shell->env);
	if (!user)
		user = "user";
	cwd = get_display_path(shell);
	// TODO: Remove (this is just to test line numbers)
	shell->prompt = ft_strjoin("\001\033[91m\002[", ft_itoa(shell->line_number));
	// TODO: update to ft_strjoinfree?
	shell->prompt = ft_strjoin(shell->prompt, "] \001\033[1;30;41m\002");
	shell->prompt = ft_strjoin(shell->prompt, user);
	shell->prompt = ft_strjoin(shell->prompt, "@minishell\001\033[22;33;49m\002 ");
	shell->prompt = ft_strjoin(shell->prompt, cwd);
	if (shell->exit_status)
	{
		shell->prompt = ft_strjoin(shell->prompt, "\001\033[31m\002 ");
		shell->prompt = ft_strjoin(shell->prompt, ft_itoa(shell->exit_status));
	}
	shell->prompt = ft_strjoin(shell->prompt, "\001\033[m\002 $ ");
}
