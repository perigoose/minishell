#include <stdio.h>

#include "libft.h"
#include "minishell.h"

void print_mish_error_prefix(sh_t* sh) {
    ft_putstr_fd("mish: ", 2);
    if (!sh->is_interactive) {
        ft_dprintf(2, "line %d: ", sh->cmd_line_nb);
    }
}

int err_perror(char* s, sh_t* sh) {
    print_mish_error_prefix(sh);
    perror(s);
    return 1;
}
