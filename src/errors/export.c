#include "libft.h"
#include "minishell.h"

void err_export_invalid_identifier(char* arg, sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_dprintf(2, "export: `%s': not a valid identifier\n", arg);
}
