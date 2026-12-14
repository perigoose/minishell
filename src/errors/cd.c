#include <stdio.h>

#include "libft.h"
#include "minishell.h"

int err_cd_chdir(char* path, sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putstr_fd("cd: ", 2);
    perror(path);
    return 1;
}

void err_cd_home_not_set(sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putendl_fd("cd: HOME not set", 2);
}

void err_cd_null_directory(sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putendl_fd("cd: null directory", 2);
}

void err_cd_oldpwd_not_set(sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putendl_fd("cd: OLDPWD not set", 2);
}

int err_cd_too_many_arguments(sh_t* sh) {
    print_mish_error_prefix(sh);
    ft_putendl_fd("cd: too many arguments", 2);
    return 2;
}
