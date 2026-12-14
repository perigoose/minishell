#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

static char* get_first_valid_path(char* cmd, char** paths) {
    int i;
    char* tmp_path;
    char* path;

    i = 0;
    while (paths[i]) {
        tmp_path = xstrjoin(paths[i], "/");
        path = xstrjoinfree(tmp_path, cmd, S1);
        if (!access(path, X_OK)) {
            return path;
        }
        free(path);
        i++;
    }
    return NULL;
}

char* resolve_path(char* cmd, env_t* env) {
    char* path_var;
    char** paths;
    char* path;

    if (ft_isinset('/', cmd)) {
        return xstrdup(cmd);
    }
    path_var = get_env_var_value(env, "PATH");
    if (!path_var) {
        return NULL;
    }
    paths = xsplit(path_var, ':');
    path = get_first_valid_path(cmd, paths);
    ft_arrfree(paths);
    return path;
}

static int is_directory(const char* path) {
    struct stat buf;

    if (stat(path, &buf) == -1) {
        return 0;
    }
    return S_ISDIR(buf.st_mode);
}

int check_exec_access(char* path, char* cmd, sh_t* sh) {
    if (is_directory(path)) {
        return err_cmd_is_dir(cmd, sh);
    }
    if (access(path, F_OK) == -1) {
        return err_cmd_no_such_file(cmd, sh);
    }
    if (access(path, X_OK) == -1) {
        return err_cmd_no_permission(cmd, sh);
    }
    return 0;
}
