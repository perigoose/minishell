#include "minishell.h"

void	print_mish_error_prefix(t_sh *sh)
{
	ft_putstr_fd("mish: ", 2);
	if (!sh->is_interactive)
		ft_dprintf(2, "line %d: ", sh->line_number);
}

int	err_export_invalid_identifier(char *arg, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "export: `%s': not a valid identifier\n", arg);
	return (1);
}

int	err_perror(char *s, t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror(s);
	return (1);
}

// TODO: Fix with the correct error
int	err_heredoc_tmp(t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_putendl_fd("heredoc error(TMP)", 2);
	return (2);
}
