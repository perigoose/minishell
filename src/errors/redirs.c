#include <stdio.h>

#include "libft.h"
#include "minishell.h"

void err_redir_ambiguous(redir_t* redir, sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_dprintf(2, "%s: ambiguous redirect\n", redir->file);
}

void err_redir_dup2(sh_t* sh) {
    print_mish_error_prefix(sh);
    perror("dup2");
}

void err_redir_perror(redir_t* redir, sh_t* sh) {
    print_mish_error_prefix(sh);
    perror(redir->file);
}
