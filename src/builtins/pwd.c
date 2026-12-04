#include "minishell.h"

int my_pwd(sh_t* sh) {
    char cwd[PATH_MAX];

    if (!getcwd(cwd, sizeof(cwd))) {
        err_perror("pwd", sh);
        return 1;
    }
    ft_putendl_fd(cwd, 1);
    return 0;
}
