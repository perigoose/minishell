#include "minishell.h"

void	err_export_invalid_identifier(char *arg, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "export: `%s': not a valid identifier\n", arg);
}
