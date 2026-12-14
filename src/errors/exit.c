#include "libft.h"
#include "minishell.h"

int err_exit_numeric_argument(char* arg, sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_dprintf(2, "exit: %s: numeric argument required\n", arg);
    return 2;
}

int err_exit_too_many_arguments(sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putendl_fd("exit: too many arguments", 2);
    return 2;
}
