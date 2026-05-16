#include "minishell.h"

void	print_mish_error_prefix(t_sh *sh)
{
	ft_putstr_fd("mish: ", 2);
	if (!sh->is_interactive)
		ft_dprintf(2, "line %d: ", sh->cmd_line_nb);
}

int	err_perror(char *s, t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror(s);
	return (1);
}
