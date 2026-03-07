#include "minishell.h"

// TEST: Does not setting args to NULL create a dangling pointer ?
void	cmd_error(char **args)
{
	ft_putstr_fd("minishell: ", 2);
	if (args[0])
		ft_putstr_fd(args[0], 2);
	ft_putendl_fd(": command not found", 2);
	free_array(args);
	exit(127);
}

// TODO: Switch to real error handling
void	stub_error(void)
{
	return ;
}
