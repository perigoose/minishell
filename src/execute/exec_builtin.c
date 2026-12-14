#include <unistd.h>

#include "libft.h"
#include "minishell.h"

int is_builtin(char* cmd_name) {
    return !ft_strcmp("cd", cmd_name) || !ft_strcmp("echo", cmd_name) ||
           !ft_strcmp("env", cmd_name) || !ft_strcmp("exit", cmd_name) ||
           !ft_strcmp("export", cmd_name) || !ft_strcmp("pwd", cmd_name) ||
           !ft_strcmp("unset", cmd_name);
}

static int executor_builtin(cmd_t* cmd, sh_t* sh) {
    if (!ft_strcmp("cd", cmd->argv[0])) {
        return my_cd(cmd, sh);
    }
    if (!ft_strcmp("echo", cmd->argv[0])) {
        return my_echo(cmd->argv);
    }
    if (!ft_strcmp("env", cmd->argv[0])) {
        return my_env(sh);
    }
    if (!ft_strcmp("exit", cmd->argv[0])) {
        return my_exit(cmd->argv, sh);
    }
    if (!ft_strcmp("export", cmd->argv[0])) {
        return my_export(cmd->argv, sh);
    }
    if (!ft_strcmp("pwd", cmd->argv[0])) {
        return my_pwd(sh);
    }
    return my_unset(cmd->argv, sh);
}

static int save_redirected_fds(redir_t* redirs, int saved[3]) {
    saved[0] = -1;
    saved[1] = -1;
    saved[2] = -1;
    while (redirs) {
        if (saved[redirs->fd_org] == -1) {
            saved[redirs->fd_org] = dup(redirs->fd_org);
            if (saved[redirs->fd_org] == -1) {
                return 0;
            }
        }
        redirs = redirs->next;
    }
    return 1;
}

static void restore_redirected_fds(int saved[3]) {
    int i;

    i = 0;
    while (i < 3) {
        if (saved[i] != -1) {
            dup2(saved[i], i);
            close(saved[i]);
        }
        i++;
    }
}

int exec_builtin_parent(cmd_t* cmd, sh_t* sh) {
    int saved[3];
    int status;

    if (!save_redirected_fds(cmd->redirs, saved)) {
        return err_perror("dup", sh);
    }
    if (!handle_redirections(cmd->redirs, sh)) {
        status = 1;
    } else {
        status = executor_builtin(cmd, sh);
    }
    restore_redirected_fds(saved);
    return status;
}
