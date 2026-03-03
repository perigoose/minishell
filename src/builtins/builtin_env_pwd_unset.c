/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env_pwd_unset.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 11:50:37 by sthirry           #+#    #+#             */
/*   Updated: 2026/03/03 13:09:21 by lrussier         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(t_shell *shell)
{
	t_env	*current;

	current = shell->env;
	while (current)
	{
		if (current->is_exported)
			printf("%s=%s\n", current->key, current->value);
		current = current->next;
	}
	shell->exit_status = 0;
	return (0);
}

int	builtin_pwd(t_shell *shell)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) == NULL)
	{
		perror("pwd");
		shell->exit_status = 1;
		return (1);
	}
	printf("%s\n", cwd);
	shell->exit_status = 0;
	return (0);
}

static void	env_remove(t_env **env, char *var)
{
	t_env	*cur;
	t_env	*prev;
	int		var_len;

	var_len = ft_strlen(var);
	cur = *env;
	prev = NULL;
	while (cur)
	{
		if (ft_strncmp(cur->key, var, var_len) == 0)
		{
			if (prev)
				prev->next = cur->next;
			else
				*env = cur->next;
			free(cur->key);
			free(cur->value);
			free(cur);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}

int	builtin_unset(t_shell *shell, char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		env_remove(&shell->env, argv[i]);
		i++;
	}
	shell->exit_status = 0;
	return (0);
}
