#include "libft.h"
#include "minishell.h"

int is_valid_identifier(char* str) {
    if (!str || !*str) {
        return 0;
    }
    if (!ft_isalpha(*str) && *str != '_') {
        return 0;
    }
    str++;
    while (*str && *str != '=') {
        if (!ft_isalnum(*str) && *str != '_') {
            return 0;
        }
        str++;
    }
    return 1;
}

static int handle_export_arg(char* arg, sh_t* sh) {
    if (!is_valid_identifier(arg)) {
        err_export_invalid_identifier(arg, sh);
        return 0;
    }
    parse_and_set_env_var(&sh->env, arg, 1);
    return 1;
}

int my_export(char** argv, sh_t* sh) {
    int status;

    if (!argv[1]) {
        print_export(sh);
        return 0;
    }
    argv++;
    status = 0;
    while (*argv) {
        if (!handle_export_arg(*argv++, sh)) {
            status = 1;
        }
    }
    return status;
}
