#include "minishell.h"

int	builtin_unset(t_shell *shell, char **argv)
{
	argv++;
	while (*argv)
		remove_env_var(&shell->env, *argv++);
	return (0);
}
