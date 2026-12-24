#include <stdlib.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

void child_exit(char* path, char** envp, sh_t* sh, int status) {
    free(path);
    ft_arrfree(envp);
    free_sh(sh);
    exit(status);
}

void close_inherited_fds(sh_t* sh) {
    if (sh->saved_stdin >= 0) {
        close(sh->saved_stdin);
        sh->saved_stdin = -1;
    }
}

static void setup_child_exec(cmd_t* cmd, sh_t* sh) {
    close_inherited_fds(sh);
    get_next_line(-1);
    sig_setup_child_signals();
    if (!handle_redirections(cmd->redirs, sh)) {
        child_exit(NULL, NULL, sh, 1);
    }
    apply_assigns_to_env(&sh->env, cmd->assigns, 1);
    if (!cmd->argv || !cmd->argv[0]) {
        child_exit(NULL, NULL, sh, 0);
    }
    if (!*cmd->argv[0]) {
        child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
    }
}

static char* resolve_and_check(cmd_t* cmd, sh_t* sh) {
    char* path;
    int error;

    path = resolve_path(cmd->argv[0], sh->env);
    if (!path) {
        child_exit(NULL, NULL, sh, err_cmd_not_found(cmd->argv[0], sh));
    }
    error = check_exec_access(path, cmd->argv[0], sh);
    if (error) {
        child_exit(path, NULL, sh, error);
    }
    return path;
}

void executor_child(cmd_t* cmd, sh_t* sh) {
    char* path;
    char** envp;

    setup_child_exec(cmd, sh);
    path = resolve_and_check(cmd, sh);
    envp = env_list_to_array(sh->env);
    execve(path, cmd->argv, envp);
    err_perror("execve", sh);
    child_exit(path, envp, sh, 126);
}
