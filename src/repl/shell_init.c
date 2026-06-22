#include "minishell.h"

static void	set_shlvl(t_sh *sh)
{
	char	*str;
	int		lvl;

	str = get_env_var_value(sh->env, "SHLVL");
	if (!str)
		lvl = 1;
	else
		lvl = ft_atoi(str) + 1;
	str = xitoa(lvl);
	set_env_var(&sh->env, "SHLVL", str, 1);
	free(str);
}

int	init_shell(t_sh *sh, char **envp)
{
	ft_bzero(sh, sizeof(t_sh));
	sh->env = init_env(envp);
	// TODO: est-ce qu'on peut vraiment avoir un env NULL ici ?
	if (!sh->env)
		return (0);
	set_shlvl(sh);
	set_env_var(&sh->env, "0", "mish", 0);
	sh->is_running = 1;
	sh->is_interactive = isatty(STDIN_FILENO);
	sh->saved_stdin = -1;
	return (1);
}
