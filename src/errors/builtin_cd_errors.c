#include "minishell.h"

int	err_cd_too_many_arguments(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("cd: too many arguments", 2);
	return (2);
}

// TODO: find a better name
int	err_cd_perror(char **argv, t_shell *shell)
{
	print_error_prefix(shell);
	ft_putstr_fd("cd: ", 2);
	perror(argv[1]);
	return (1);
}

void	*err_cd_null_directory(t_shell *shell)
{
	print_error_prefix(shell);
	ft_putendl_fd("cd: null directory", 2);
	return (NULL);
}
