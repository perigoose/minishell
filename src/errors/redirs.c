#include "minishell.h"

void	err_redir_ambiguous(t_redir *redir, t_sh *sh)
{
	print_mish_error_prefix(sh);
	ft_dprintf(2, "%s: ambiguous redirect\n", redir->file);
}

void	err_redir_dup2(t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror("dup2");
}

void	err_redir_perror(t_redir *redir, t_sh *sh)
{
	print_mish_error_prefix(sh);
	perror(redir->file);
}
