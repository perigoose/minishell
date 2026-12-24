#include <sys/wait.h>
#include <unistd.h>

#include "minishell.h"

int exec_cmd(cmd_t* cmd, sh_t* sh) {
    pid_t pid;
    int status;

    expand_argv(cmd, sh);
    if (cmd->argv) {
        split_assigns(cmd);
    }
    if ((!cmd->argv || !cmd->argv[0]) && cmd->assigns) {
        exec_pure_assign(cmd, sh);
        return 0;
    }
    if (cmd->argv && cmd->argv[0] && is_builtin(cmd->argv[0])) {
        return exec_builtin_parent(cmd, sh);
    }
    sig_sigint_ignore();
    pid = fork();
    if (pid == -1) {
        sig_setup_parent_signals();
        return err_perror("fork", sh);
    }
    if (pid == 0) {
        executor_child(cmd, sh);
    }
    waitpid(pid, &status, 0);
    sig_setup_parent_signals();
    return handle_child_status(status);
}
