#include <limits.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

static char* get_home_path(sh_t* sh) {
    char* path;

    path = get_env_var_value(sh->env, "HOME");
    if (!path) {
        err_cd_home_not_set(sh);
        return NULL;
    }
    return path;
}

static char* get_old_pwd_path(sh_t* sh) {
    char* path;

    path = get_env_var_value(sh->env, "OLDPWD");
    if (!path) {
        err_cd_oldpwd_not_set(sh);
        return NULL;
    }
    return path;
}

static char* get_cd_path(sh_t* sh, cmd_t* cmd) {
    char** argv;

    argv = cmd->argv;
    if (!argv[1] || (argv[1][0] == '~' && !argv[1][1] && !was_quoted(cmd, 1))) {
        return get_home_path(sh);
    }
    if (!*argv[1]) {
        err_cd_null_directory(sh);
        return NULL;
    }
    if (argv[1][0] == '-' && !argv[1][1]) {
        return get_old_pwd_path(sh);
    }
    return argv[1];
}

int my_cd(cmd_t* cmd, sh_t* sh) {
    char* path;
    char cwd[PATH_MAX];

    if (cmd->argv[1] && cmd->argv[2]) {
        return err_cd_too_many_arguments(sh);
    }
    path = get_cd_path(sh, cmd);
    if (!path) {
        return 1;
    }
    getcwd(cwd, PATH_MAX);
    if (chdir(path) == -1) {
        return err_cd_chdir(path, sh);
    }
    if (cmd->argv[1] && cmd->argv[1][0] == '-' && !cmd->argv[1][1]) {
        ft_putendl_fd(path, 1);
    }
    set_env_var(&sh->env, "OLDPWD", cwd, 1);
    getcwd(cwd, PATH_MAX);
    set_env_var(&sh->env, "PWD", cwd, 1);
    return 0;
}
