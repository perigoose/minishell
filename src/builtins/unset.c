#include "minishell.h"

int	my_unset(char **argv, t_sh *sh)
{
	argv++;
	while (*argv)
		remove_env_var(&sh->env, *argv++);
	return (0);
}
