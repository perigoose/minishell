#include "minishell.h"

int	err_exit_numeric_argument(char *arg, t_shell *shell)
{
	print_error_prefix(shell);
	ft_dprintf(2, "exit: %s: numeric argument required\n", arg);
	return (2);
}

int	err_exit_too_many_arguments(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("exit: too many arguments", 2);
	return (2);
}

