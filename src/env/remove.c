#include "minishell.h"

void	remove_env_var(t_env **env, char *key)
{
	t_env	*to_free;

	while (*env)
	{
		if (!ft_strcmp(key, (*env)->key))
		{
			to_free = *env;
			*env = (*env)->next;
			free(to_free->key);
			free(to_free->value);
			free(to_free);
			return ;
		}
		env = &(*env)->next;
	}
}
