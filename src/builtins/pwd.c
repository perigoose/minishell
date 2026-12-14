#include <limits.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

int my_pwd(sh_t* sh) {
    char cwd[PATH_MAX];

    if (!getcwd(cwd, sizeof(cwd))) {
        return err_perror("pwd", sh);
    }
    ft_putendl_fd(cwd, 1);
    return 0;
}
