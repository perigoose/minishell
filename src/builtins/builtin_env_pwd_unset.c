/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sthirry <sthirry@student.42belgium.be>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 11:50:37 by sthirry           #+#    #+#             */
/*   Updated: 2026/02/24 16:36:30 by sthirry          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(t_shell *shell)
{
	t_env	*cur;

	cur = shell->env;
	while (cur)
	{
		if (cur->exported)
			printf("%s=%s\n", cur->key, cur->value);
		cur = cur->next;
	}
	shell->last_status = 0;
	return (0);
}

int	builtin_pwd(t_shell *shell)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) == NULL)
	{
		perror("pwd");
		shell->last_status = 1;
		return (1);
	}
	printf("%s\n", cwd);
	shell->last_status = 0;
	return (0);
}

static void	env_remove(t_env **env, char *key)
{
	t_env	*cur;
	t_env	*prev;

	cur = *env;
	prev = NULL;
	while (cur)
	{
		if (ft_strcmp(cur->key, key) == 0)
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
	shell->last_status = 0;
	return (0);
}
