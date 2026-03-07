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
