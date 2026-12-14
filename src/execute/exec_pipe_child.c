#include <stdlib.h>
#include <unistd.h>

#include "libft.h"
#include "minishell.h"

static void close_other_heredocs(list_t* cmds, list_t* current) {
    redir_t* redir;

    while (cmds) {
        if (cmds != current) {
            redir = ((cmd_t*)cmds->content)->redirs;
            while (redir) {
                if (redir->type == HEREDOC && redir->hdc_fd >= 0) {
                    close(redir->hdc_fd);
                    redir->hdc_fd = -1;
                }
                redir = redir->next;
            }
        }
        cmds = cmds->next;
    }
}

static int setup_pipe_fds(int prev_read, int* fd, int has_next) {
    if (prev_read != -1) {
        if (dup2(prev_read, STDIN_FILENO) == -1) {
            return 0;
        }
        close(prev_read);
    }
    if (has_next) {
        close(fd[0]);
        if (dup2(fd[1], STDOUT_FILENO) == -1) {
            return 0;
        }
        close(fd[1]);
    }
    return 1;
}

static void free_inherited_state(list_t* cmds) {
    ft_lstclear(&cmds, NULL);
    get_next_line(-1);
}

static void dispatch_pipe_cmd(cmd_t* cmd, sh_t* sh) {
    int status;

    expand_argv(cmd, sh);
    split_assigns(cmd);
    if (!cmd->argv || !cmd->argv[0]) {
        child_exit(NULL, NULL, sh, 0);
    }
    if (is_builtin(cmd->argv[0])) {
        apply_assigns_to_env(&sh->env, cmd->assigns, 0);
        sig_sigpipe_ignore();
        status = exec_builtin_parent(cmd, sh);
        child_exit(NULL, NULL, sh, status);
    }
    apply_assigns_to_env(&sh->env, cmd->assigns, 1);
    executor_child(cmd, sh);
}

void exec_pipe_child(pipe_ctx_t* ctx, sh_t* sh) {
    cmd_t* target;

    close_inherited_fds(sh);
    close_other_heredocs(ctx->head, ctx->cmd);
    sig_setup_child_signals();
    if (!setup_pipe_fds(ctx->prev_read, ctx->fd, ctx->cmd->next != NULL)) {
        exit(err_perror("dup2", sh));
    }
    target = (cmd_t*)ctx->cmd->content;
    free_inherited_state(ctx->head);
    dispatch_pipe_cmd(target, sh);
}
