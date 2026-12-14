#include "libft.h"
#include "minishell.h"

int err_heredoc_eof(redir_t* redir, int start_line_nb, sh_t* sh) {
    ft_putstr_fd("mish: ", 2);
    if (!sh->is_interactive) {
        ft_dprintf(2, "line %d: ", sh->line_nb);
    }
    ft_dprintf(2, "warning: here-document at line %d ", start_line_nb);
    ft_dprintf(2, "delimited by end-of-file (wanted `%s')\n", redir->file);
    return 1;
}
